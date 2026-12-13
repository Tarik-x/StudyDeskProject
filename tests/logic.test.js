const fs=require('fs');const vm=require('vm');const assert=require('assert');const path=require('path');
const root=path.join(__dirname,'..');const nodes=JSON.parse(fs.readFileSync(path.join(root,'node-red/flows.json')));
let checks=0;
function ok(v,message){assert(v,message);checks++;}
function runner(name,customContext){
 const n=nodes.find(n=>n.name===name&&n.type==='function');assert(n,name);
 const state={};const context=customContext||{get:k=>state[k],set:(k,v)=>state[k]=v};
 return (msg)=>new Function('msg','context','flow','node',n.func)(msg,context,context,{});
}
for(const n of nodes.filter(n=>n.type==='function')) { new Function('msg','context','flow','node',n.func);checks++; }
const ids=new Set(nodes.map(n=>n.id));ok(ids.size===nodes.length,'unique IDs');
for(const n of nodes){
 for(const row of n.wires||[])for(const target of row)ok(ids.has(target),'wire target '+target);
 for(const key of ['z','serial','group','page','ui','theme'])if(n[key])ok(ids.has(n[key]),key+' '+n[key]);
}
const parse=runner('Validate and parse readings');
const base='T=25.0;H=40.0;L=20;D=35.0;Q=60;M=0;E=1';
let p=parse({payload:base}).payload;ok(p.lowLight&&p.ledOn&&p.distanceCm===35,'valid telemetry');ok(p.lightVoltage===.10,'voltage conversion');
for(const [a,b] of [['H=40.0','H=150.0'],['T=25.0','T=abc'],['T=25.0','T=-1.0'],['L=20','L=1024'],['D=35.0','D=401'],['D=35.0','D=-2'],['Q=60','Q=1024'],['M=0','M=3'],['E=1','E=2']])ok(parse({payload:base.replace(a,b)})===null,'reject '+b);
for(const x of [null,{},'ERROR=DHT11',base+';X=1',base+' junk',base.slice(0,-4)])ok(parse({payload:x})===null,'malformed rejected');
ok(parse({payload:base.replace('D=35.0','D=-1.0')}).payload.distanceCm===null,'timeout becomes unknown');
ok(parse({payload:base.replace('L=20','L=60')}).payload.lowLight===false,'threshold equality');
ok(parse({payload:base.replace('T=25.0','T=50').replace('H=40.0','H=100').replace('L=20','L=1023').replace('D=35.0','D=400').replace('Q=60','Q=1023')}),'upper bounds');
ok(parse({payload:base.replace('T=25.0','T=0').replace('H=40.0','H=0').replace('L=20','L=0').replace('D=35.0','D=2').replace('Q=60','Q=0')}),'lower bounds');
const stats=runner('Calculate Statistics');
let r=stats({payload:{temperature:20,lowLight:true}}).payload;
ok(r.averageTemperature===20&&r.temperatureStdDev===0&&r.lowLightPercent===100,'one sample');
r=stats({payload:{temperature:24,lowLight:false}}).payload;
ok(r.averageTemperature===22&&r.temperatureStdDev===2&&r.lowLightPercent===50&&r.maxTemperature===24,'known mean SD percentage');
for(let i=0;i<60;i++)r=stats({payload:{temperature:10,lowLight:false}}).payload;
ok(r.windowCount===60&&r.sampleCount===10&&r.averageTemperature===10&&r.temperatureStdDev===0&&r.lowLightPercent===0&&r.maxTemperature===24,'window evicts old values but retains session maximum');
r=stats({topic:'reset',payload:'reset'}).payload;ok(r.windowCount===0&&r.sampleCount===0,'reset immediate');
r=stats({payload:{temperature:7,lowLight:true}}).payload;ok(r.maxTemperature===7&&r.averageTemperature===7&&r.windowCount===1,'reset clears maximum and window');
const cmd=runner('Validate dashboard commands');
for(const [topic,payload,text]of [['led','AUTO','LED=AUTO'],['led','ON','LED=ON'],['led','OFF','LED=OFF'],['beep','BEEP','BEEP'],['threshold',0,'LIGHT=0'],['threshold','1023','LIGHT=1023']])ok(cmd({topic,payload})[0].payload===text+'\n','command '+text);
for(const x of [{topic:'threshold',payload:1024},{topic:'threshold',payload:2.5},{topic:'threshold',payload:true},{topic:'threshold',payload:'60junk'},{topic:'led',payload:'ON\nBEEP'},{topic:'beep',payload:'other'},{topic:'exec',payload:'BEEP'}])ok(cmd(x)===null,'invalid command');
const feedback=runner('Read back applied settings')({payload:p});ok(feedback[1].payload===60&&feedback[0].payload.includes('ON'),'applied feedback');
const distance=runner('Distance and nearby object');ok(distance({payload:{distanceCm:null}}).payload.includes('Unknown'),'unknown never absent');ok(distance({payload:{distanceCm:20}}).payload.includes('Object nearby'),'nearby');ok(distance({payload:{distanceCm:60}}).payload.includes('No object within'),'presence boundary');
const templates=nodes.filter(n=>n.type==='ui-template');ok(templates.length===1&&templates[0].templateScope==='site:style','CSS across pages');
ok(nodes.filter(n=>n.type==='ui-page').length===2,'two dashboard pages');
ok(nodes.filter(n=>n.type==='serial-port').length===1,'one shared serial port');
// Isolation: no manual test can reach the live UI or physical serial output.
const byId=Object.fromEntries(nodes.map(n=>[n.id,n]));
function reachable(id,seen=new Set()){if(seen.has(id))return seen;seen.add(id);for(const row of byId[id].wires||[])for(const t of row)reachable(t,seen);return seen;}
for(const n of nodes.filter(n=>n.type==='inject'&&n.z==='39fa3b29597919c9'))for(const id of reachable(n.id))ok(byId[id].z===n.z,'test isolation');
for(const n of nodes.filter(n=>n.type==='inject'))ok(!reachable(n.id).has('c2d2000000000004'),'no automatic actuator commands');
console.log(`PASS: ${checks} JavaScript / flow checks. No physical hardware test performed.`);
