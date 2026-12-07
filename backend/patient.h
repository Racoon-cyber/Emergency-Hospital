<!doctype html>
<html lang="en"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1, viewport-fit=cover">
<title>Emergency Hospital Management System – OS Simulator</title>
<style>
:root{--bg:#f6f7f9;--card:#fff;--tx:#1b1f24;--mu:#5b6470;--bd:#d8dce2;--ac:#0b6e99;--bad:#c0392b;--ok:#1e8449;--wa:#b9770e;box-sizing:border-box;padding-top:env(safe-area-inset-top,0px);padding-bottom:env(safe-area-inset-bottom,0px)}
@media (prefers-color-scheme:dark){:root:not([data-theme="light"]){--bg:#14181d;--card:#1c2229;--tx:#e8ebef;--mu:#9aa5b1;--bd:#333c46;--ac:#4cb8e6;--bad:#ff7a6b;--ok:#4fd18b;--wa:#f0b04a;color-scheme:dark}}
:root[data-theme="dark"]{--bg:#14181d;--card:#1c2229;--tx:#e8ebef;--mu:#9aa5b1;--bd:#333c46;--ac:#4cb8e6;--bad:#ff7a6b;--ok:#4fd18b;--wa:#f0b04a;color-scheme:dark}
html{scroll-padding-top:env(safe-area-inset-top,0px)}
body{margin:0;background:var(--bg);color:var(--tx);font:15px/1.5 system-ui,-apple-system,"Segoe UI",Roboto,sans-serif}
main{max-width:980px;margin:0 auto;padding:16px}
h1{font-size:22px;margin:4px 0}h2{font-size:17px;margin:0 0 10px}
.sub{color:var(--mu);margin:0 0 14px}
section{background:var(--card);border:1px solid var(--bd);border-radius:10px;padding:14px;margin:14px 0}
.sc{overflow-x:auto}
table{border-collapse:collapse;width:100%;font-size:14px}
th,td{padding:4px 6px;border-bottom:1px solid var(--bd);text-align:left;white-space:nowrap}
th{color:var(--mu);font-weight:600}
input,select{background:var(--bg);color:var(--tx);border:1px solid var(--bd);border-radius:6px;padding:4px 6px;font:inherit}
td input{width:62px}
button{background:var(--ac);color:#fff;border:0;border-radius:6px;padding:6px 12px;font:inherit;cursor:pointer;margin:2px 4px 2px 0}
button.g{background:transparent;color:var(--ac);border:1px solid var(--ac)}
.row{display:flex;flex-wrap:wrap;gap:10px;align-items:center;margin:8px 0}
.gantt{display:flex;margin:10px 0 22px;min-width:520px}
.gb{color:#fff;text-align:center;font-size:13px;padding:6px 0;position:relative;border-right:1px solid var(--card);min-width:18px}
.gb small{position:absolute;left:0;bottom:-18px;color:var(--mu);font-size:11px}
.chip{display:inline-block;padding:1px 8px;border-radius:10px;font-size:12px;border:1px solid currentColor}
.Running,.ok{color:var(--ok)}.Ready{color:var(--ac)}.New{color:var(--mu)}.Terminated{color:var(--mu)}.bad,.Deadlocked{color:var(--bad)}.wa{color:var(--wa)}
.kv{display:flex;flex-wrap:wrap;gap:8px}.kv div{border:1px solid var(--bd);border-radius:8px;padding:6px 10px}.kv b{display:block;font-size:17px}
pre{background:var(--bg);border:1px solid var(--bd);border-radius:8px;padding:8px;max-height:200px;overflow:auto;font-size:13px;margin:8px 0 0}
details{margin:8px 0}
td input[type=text]{width:112px}
.ea{stroke:var(--ok);stroke-width:2;fill:none}.er{stroke:var(--bad);stroke-width:2;stroke-dasharray:6 4;fill:none}.ew{stroke:var(--mu);stroke-width:2;fill:none}.ed{stroke:var(--bad);stroke-width:2.5;fill:none}
.ma{fill:var(--ok)}.mr{fill:var(--bad)}.mw{fill:var(--mu)}
.pn{fill:var(--card);stroke:var(--ac);stroke-width:2}.pn.dl{stroke:var(--bad);stroke-width:3}.rn{fill:var(--card);stroke:var(--tx);stroke-width:1.5}
svg text{fill:var(--tx);font:12px system-ui,sans-serif}.lb{paint-order:stroke;stroke:var(--card);stroke-width:4px;font-weight:700}
.bestc{color:var(--ok);font-weight:700}
</style></head><body><main>
<h1>Emergency Hospital Management System</h1>
<p class="sub">Operating-system simulation: patients are processes, hospital equipment is a set of resources. Covers FCFS, SJF, SRTF, Priority (non-preemptive and preemptive) and Round Robin scheduling, resource allocation, deadlock detection, recovery and performance metrics.</p>
<details><summary>Hospital scenario to OS concept mapping</summary>
<div class="sc"><table><tr><th>Hospital<th>OS concept</tr>
<tr><td>New patient arrives<td>Process creation</tr><tr><td>Patient record<td>PCB (id, arrival, burst, priority, resources, state)</tr>
<tr><td>Waiting for treatment<td>Ready queue</tr><tr><td>Under treatment<td>Running</tr><tr><td>Waiting for a resource<td>Waiting / blocked</tr>
<tr><td>ICU beds, ventilators, OT, diagnostics<td>Resources with limited instances</tr><tr><td>Holds a ventilator, waits for an ICU bed<td>Hold and wait</tr>
<tr><td>Patients wait on each other<td>Deadlock</tr><tr><td>Release or reallocate resources<td>Recovery</tr><tr><td>Patient leaves<td>Termination</tr></table></div></details>

<section><h2>1. Hospital resources (total instances)</h2>
<div class="row" id="tot"></div></section>

<section><h2>2. Patient processes (PCB)</h2>
<p class="sub">Priority: 1 = most urgent. Resource columns = units each patient needs while being treated.</p>
<div class="sc"><table id="pt"></table></div>
<button onclick="S.P.push({name:'',id:'P'+(S.P.length+1),at:0,bt:1,pr:1,n:[0,0,0,0]});rP()">+ Add patient</button>
<button class="g" onclick="sample()">Load sample</button></section>

<section><h2>3. CPU scheduling</h2>
<div class="row"><label>Algorithm <select id="alg" onchange="qv()"><option value="FCFS">FCFS</option><option value="SJF">SJF (non-preemptive)</option><option value="SRTF">SRTF (preemptive SJF)</option><option value="PR">Priority (non-preemptive)</option><option value="PRP">Priority (preemptive)</option><option value="RR">Round Robin</option></select></label>
<label id="ql" style="display:none">Time quantum <input id="q" type="number" min="1" value="2" style="width:60px"></label>
<button onclick="run()">Run simulation</button><button class="g" onclick="cmp()">Compare all algorithms</button></div>
<div id="out"></div></section>

<section><h2>4. Resource allocation, request tracking and deadlock detection</h2>
<p class="sub">Each row shows what a patient currently holds (Allocation) and still waits for (Request). Detection uses the Work/Finish algorithm.</p>
<div class="row"><button onclick="scen()">Load deadlock scenario</button><button class="g" onclick="S.D.push({name:'',id:'P'+(S.D.length+1),pr:1,a:[0,0,0,0],r:[0,0,0,0],st:'Active'});rD()">+ Add row</button><button class="g" onclick="S.D=[];S.aff=0;S.steps=0;rD()">Clear</button></div>
<div class="sc"><table id="dt"></table></div><div id="dres"></div>
<div class="row"><label>Victim selection <select id="rs"><option value="prio">Lowest priority (least urgent)</option><option value="min">Holds fewest resources</option></select></label>
<label>Recovery action <select id="rm"><option value="term">Terminate victim</option><option value="pre">Preempt resources (victim restarts)</option></select></label>
<button onclick="recover()">Recover one step</button></div>
<pre id="log">Log is empty.</pre></section>

<section><h2>5. Resource allocation graph and wait-for graph</h2><p class="sub">Drawn live from the Allocation and Request matrix in section 4. Terminated patients disappear from the graphs, so you can watch recovery break the cycle.</p><div id="graphs"></div></section>

<section><h2>6. Performance analysis</h2><p class="sub">Compares all six algorithms on the patients in section 2 (Round Robin uses the quantum from section 3, default 2; select Round Robin there to change it) and summarises the deadlock impact from section 4. Best value in each column is shown in green.</p><button onclick="perf()">Generate performance analysis</button><div id="perf"></div></section>

<script>
const RN=['ICU Bed','Ventilator','Op. Theatre','Diagnostic'];
const S={tot:[2,2,1,1],P:[],D:[],aff:0,steps:0};
let L=[],last=null;
const $=id=>document.getElementById(id);
const sum=a=>a.reduce((x,y)=>x+y,0);
const col=id=>`hsl(${(parseInt(String(id).replace(/\D/g,''))||1)*67%360} 55% 42%)`;
const f1=x=>(Math.round(x*100)/100).toString();
function I(a,i,k,v,j){return `<input type="${k=='id'||k=='name'?'text':'number'}" min="0" value="${v}" onchange="sv('${a}',${i},'${k}',this.value${j===undefined?'':','+j})">`}
function sv(a,i,k,v,j){const o=S[a][i];if(j!==undefined)o[k][j]=Math.max(0,+v||0);else o[k]=k=='id'||k=='name'?v:Math.max(0,+v||0);if(a=='D')rD()}
function rT(){$('tot').innerHTML=RN.map((n,k)=>`<label>${n} <input type="number" min="1" value="${S.tot[k]}" style="width:60px" onchange="S.tot[${k}]=Math.max(1,+this.value||1);rD()"></label>`).join('')}
function sample(){S.P=[['P1',0,8,3,[1,1,0,0]],['P2',1,4,1,[1,1,0,1]],['P3',2,9,4,[0,0,1,0]],['P4',3,5,2,[1,0,1,1]],['P5',4,2,1,[0,1,0,1]]].map((x,i)=>({name:['Arjun Kumar','Meena Iyer','Rahul Nair','Sara Khan','Divya Rao'][i],id:x[0],at:x[1],bt:x[2],pr:x[3],n:x[4]}));rP()}
function rP(){$('pt').innerHTML='<tr><th>Patient name<th>PID<th>Arrival<th>Burst<th>Priority<th>'+RN.join('<th>')+'<th></tr>'+S.P.map((p,i)=>`<tr><td>${I('P',i,'name',p.name)}<td>${I('P',i,'id',p.id)}<td>${I('P',i,'at',p.at)}<td>${I('P',i,'bt',p.bt)}<td>${I('P',i,'pr',p.pr)}${p.n.map((v,j)=>'<td>'+I('P',i,'n',v,j)).join('')}<td><button class="g" onclick="S.P.splice(${i},1);rP()">✕</button></tr>`).join('')}

/* ---------- CPU scheduling ---------- */
function sched(alg,q){
 const ps=S.P.map((p,i)=>({...p,i,bt:Math.max(1,p.bt),rem:Math.max(1,p.bt),ct:null,rt:null})),n=ps.length,g=[];let t=0,d=0;
 const seg=(id,s,e)=>{const l=g[g.length-1];if(l&&l.id==id&&l.e==s)l.e=e;else g.push({id,s,e})};
 if(alg=='SRTF'||alg=='PRP'){
  while(d<n){const a=ps.filter(p=>p.ct===null&&p.at<=t);
   if(!a.length){const nx=Math.min(...ps.filter(p=>p.ct===null).map(p=>p.at));seg('idle',t,nx);t=nx;continue}
   a.sort((x,y)=>alg=='SRTF'?x.rem-y.rem||x.at-y.at||x.i-y.i:x.pr-y.pr||x.at-y.at||x.i-y.i);
   const p=a[0];if(p.rt===null)p.rt=t-p.at;
   const nxa=ps.filter(x=>x.ct===null&&x.at>t).map(x=>x.at),run=Math.min(p.rem,nxa.length?Math.min(...nxa)-t:Infinity);
   seg(p.id,t,t+run);t+=run;p.rem-=run;if(p.rem==0){p.ct=t;d++}}
 }else if(alg!='RR'){
  while(d<n){const a=ps.filter(p=>p.ct===null&&p.at<=t);
   if(!a.length){const nx=Math.min(...ps.filter(p=>p.ct===null).map(p=>p.at));seg('idle',t,nx);t=nx;continue}
   a.sort((x,y)=>alg=='SJF'?x.bt-y.bt||x.at-y.at:alg=='PR'?x.pr-y.pr||x.at-y.at:x.at-y.at||x.i-y.i);
   const p=a[0];p.rt=t-p.at;seg(p.id,t,t+p.bt);t+=p.bt;p.ct=t;d++}
 }else{
  const Q=[],inq=new Set(),add=()=>ps.filter(p=>p.at<=t&&!inq.has(p.i)).sort((a,b)=>a.at-b.at||a.i-b.i).forEach(p=>{Q.push(p);inq.add(p.i)});
  while(d<n){add();
   if(!Q.length){const nx=Math.min(...ps.filter(p=>!inq.has(p.i)).map(p=>p.at));seg('idle',t,nx);t=nx;continue}
   const p=Q.shift();if(p.rt===null)p.rt=t-p.at;const r=Math.min(q,p.rem);seg(p.id,t,t+r);t+=r;p.rem-=r;add();
   if(p.rem>0)Q.push(p);else{p.ct=t;d++}}
 }
 ps.forEach(p=>{p.tat=p.ct-p.at;p.wt=p.tat-p.bt});
 const mk=Math.max(...ps.map(p=>p.ct)),av=k=>sum(ps.map(p=>p[k]))/n;
 return{g,ps,mk,cpu:sum(ps.map(p=>p.bt))/mk*100,ru:RN.map((_,k)=>sum(ps.map(p=>p.bt*p.n[k]))/(S.tot[k]*mk)*100),wt:av('wt'),tat:av('tat'),ct:av('ct'),rt:av('rt')}}
const AN={FCFS:'FCFS',SJF:'SJF',SRTF:'SRTF',PR:'Priority',PRP:'Priority (preemptive)',RR:'Round Robin'};
function run(){
 if(!S.P.length){$('out').innerHTML='<p>Add at least one patient.</p>';return}
 const alg=$('alg').value,q=Math.max(1,+$('q').value||2),r=sched(alg,q);last=r;
 const bad=S.P.filter(p=>p.n.some((v,k)=>v>S.tot[k])).map(p=>p.id);
 $('out').innerHTML=`<h3>${AN[alg]}${alg=='RR'?' (q='+q+')':''} – Gantt chart</h3><div class="sc"><div class="gantt">${r.g.map(x=>`<div class="gb" style="flex:${x.e-x.s};background:${x.id=='idle'?'transparent':col(x.id)}" title="${x.id} ${x.s}-${x.e}">${x.id=='idle'?'':x.id}<small>${x.s}</small></div>`).join('')}<div style="position:relative"><small style="position:absolute;bottom:-18px;left:2px;color:var(--mu);font-size:11px">${r.mk}</small></div></div></div>
 ${bad.length?`<p class="bad">Warning: ${bad.join(', ')} need more units than the hospital owns, so they could never be served.</p>`:''}
 <div class="sc"><table><tr><th>Patient<th>PID<th>Arrival<th>Burst<th>Priority<th>Completion<th>Turnaround<th>Waiting<th>Response</tr>${r.ps.map(p=>`<tr><td>${p.name||'-'}<td>${p.id}<td>${p.at}<td>${p.bt}<td>${p.pr}<td>${p.ct}<td>${p.tat}<td>${p.wt}<td>${p.rt}</tr>`).join('')}</table></div>
 <div class="kv" style="margin-top:10px"><div>Avg waiting<b>${f1(r.wt)}</b></div><div>Avg turnaround<b>${f1(r.tat)}</b></div><div>Avg completion<b>${f1(r.ct)}</b></div><div>Avg response<b>${f1(r.rt)}</b></div><div>Treatment-staff utilization<b>${f1(r.cpu)}%</b></div>${RN.map((n,k)=>`<div>${n} util.<b>${f1(r.ru[k])}%</b></div>`).join('')}</div>
 <h3>Process states and resources at time t</h3><div class="row"><input id="sl" type="range" min="0" max="${r.mk}" value="0" oninput="snap()" style="flex:1;min-width:200px"><b id="tt"></b></div><div id="snap" class="sc"></div>`;
 snap()}
function snap(){
 const r=last,t=+$('sl').value;$('tt').textContent='t = '+t;
 const run=r.g.find(x=>x.id!='idle'&&x.s<=t&&t<x.e),rp=run&&r.ps.find(p=>p.id==run.id);
 const st=p=>p.at>t?'New':rp&&p.id==rp.id?'Running':p.ct<=t?'Terminated':'Ready';
 const al=rp?rp.n:[0,0,0,0];
 $('snap').innerHTML=`<table><tr><th>PID<th>State<th>Remaining ready queue / notes</tr>${r.ps.map(p=>`<tr><td>${lab(p)}<td><span class="chip ${st(p)}">${st(p)}</span><td>${st(p)=='Ready'?'in ready queue':st(p)=='Running'?'holds '+p.n.map((v,k)=>v?v+' '+RN[k]:'').filter(Boolean).join(', '):''}</tr>`).join('')}</table>
 <table style="margin-top:8px"><tr><th>Resource<th>Total<th>Allocated<th>Available</tr>${RN.map((n,k)=>`<tr><td>${n}<td>${S.tot[k]}<td>${al[k]}<td>${S.tot[k]-al[k]}</tr>`).join('')}</table>`}
function cmp(){
 if(!S.P.length)return;const q=Math.max(1,+$('q').value||2);
 const rows=Object.keys(AN).map(a=>{const r=sched(a,q);return`<tr><td>${AN[a]}<td>${f1(r.wt)}<td>${f1(r.tat)}<td>${f1(r.ct)}<td>${f1(r.rt)}<td>${r.mk}</tr>`}).join('');
 $('out').innerHTML=`<h3>Algorithm comparison (RR q=${q})</h3><div class="sc"><table><tr><th>Algorithm<th>Avg waiting<th>Avg turnaround<th>Avg completion<th>Avg response<th>Makespan</tr>${rows}</table></div>`}

/* ---------- Deadlock detection and recovery ---------- */
function scen(){
 S.tot=[2,2,1,1];rT();S.aff=0;S.steps=0;L=['Scenario loaded: P1 and P2 each hold 1 ICU bed + 1 ventilator, and each waits for the unit the other holds.'];
 S.D=[['P1',3,[1,1,0,0],[0,1,0,0]],['P2',1,[1,1,0,0],[1,0,0,0]],['P3',2,[0,0,1,0],[0,0,0,1]],['P4',2,[0,0,0,1],[0,0,0,0]]].map((x,i)=>({name:['Arjun Kumar','Meena Iyer','Rahul Nair','Sara Khan'][i],id:x[0],pr:x[1],a:x[2],r:x[3],st:'Active'}));rD()}
function detect(){
 const live=S.D.filter(d=>d.st!='Terminated');
 const av=S.tot.map((t,k)=>t-sum(live.map(d=>d.a[k]))),w=[...av];
 const fin=S.D.map(d=>d.st=='Terminated'||d.a.every(x=>!x));let ch=true;
 while(ch){ch=false;S.D.forEach((d,i)=>{if(!fin[i]&&d.r.every((x,k)=>x<=w[k])){d.a.forEach((x,k)=>w[k]+=x);fin[i]=true;ch=true}})}
 return{av,dl:S.D.map((_,i)=>i).filter(i=>!fin[i]),fin}}
function rD(){
 const{av,dl,fin}=detect();if(dl.length>S.aff)S.aff=dl.length;
 const sh=d=>d.st=='Terminated'?'Terminated':dl.includes(S.D.indexOf(d))?'Deadlocked':d.st.startsWith('Preempted')?'Ready':'Running';
 $('dt').innerHTML=`<tr><th>Patient name<th>PID<th>Priority<th>${RN.map(n=>'Alloc '+n).join('<th>')}<th>${RN.map(n=>'Req '+n).join('<th>')}<th>State</tr>`+S.D.map((d,i)=>`<tr><td>${I('D',i,'name',d.name)}<td>${I('D',i,'id',d.id)}<td>${I('D',i,'pr',d.pr)}${d.a.map((v,j)=>'<td>'+I('D',i,'a',v,j)).join('')}${d.r.map((v,j)=>'<td>'+I('D',i,'r',v,j)).join('')}<td><span class="chip ${sh(d)}">${sh(d)}</span></tr>`).join('');
 const wf=dl.map(i=>{const d=S.D[i];const hs=S.D.filter((o,j)=>j!=i&&o.st!='Terminated'&&d.r.some((x,k)=>x>av[k]&&o.a[k]>0)).map(o=>o.id);return`${d.id} waits for ${hs.join(', ')||'?'}`});
 $('dres').innerHTML=`<div class="kv" style="margin-top:10px"><div>Available now<b style="font-size:14px">${av.map((v,k)=>v+' '+RN[k]).join(' · ')}</b></div><div>Deadlock status<b class="${dl.length?'bad':'ok'}">${dl.length?'DEADLOCK DETECTED':'No deadlock (safe)'}</b></div><div>Deadlocked processes<b>${dl.length?dl.map(i=>S.D[i].id).join(', '):'none'}</b></div><div>Max affected<b>${S.aff}</b></div><div>Recovery actions<b>${S.steps}</b></div></div>${wf.length?`<p class="bad">Wait-for: ${wf.join('; ')}</p>`:''}`;
 $('log').textContent=L.length?L.join('\n'):'Log is empty.';rG()}
function recover(){
 const{dl}=detect();
 if(!dl.length){L.push('No deadlock present, nothing to recover.');rD();return}
 const v=dl.map(i=>S.D[i]).sort($('rs').value=='prio'?(a,b)=>b.pr-a.pr:(a,b)=>sum(a.a)-sum(b.a)),x=v[0];
 const held=x.a.map((n,k)=>n?n+' '+RN[k]:'').filter(Boolean).join(', ');
 if($('rm').value=='term'){x.a=[0,0,0,0];x.r=[0,0,0,0];x.st='Terminated';L.push(`Recovery ${++S.steps}: terminated ${x.id} (priority ${x.pr}), released ${held}.`)}
 else{x.r=x.r.map((q,k)=>q+x.a[k]);x.a=[0,0,0,0];x.st='Preempted (restart)';L.push(`Recovery ${++S.steps}: preempted ${held} from ${x.id}; it goes back to Ready and must re-request them.`)}
 const r=detect();L.push(r.dl.length?`Still deadlocked: ${r.dl.map(i=>S.D[i].id).join(', ')}. Run another step.`:'Deadlock resolved: all remaining processes can now finish.');rD()}

const AB=['ICU','Vent','OT','Diag'],lab=p=>p.name?p.name+' ('+p.id+')':p.id;
const mkr=(c,id)=>`<marker id="${id}" markerWidth="10" markerHeight="8" refX="9" refY="4" orient="auto"><path d="M0,0L10,4L0,8z" class="${c}"/></marker>`;

/* ---------- Graphs: RAG and WFG ---------- */
function rG(){
 const live=S.D.filter(d=>d.st!='Terminated'),{av,dl}=detect(),dids=dl.map(i=>S.D[i].id);
 if(!live.length){$('graphs').innerHTML='<p class="sub">No active processes to draw. Load the deadlock scenario in section 4.</p>';return}
 const n=live.length,W=640,H=Math.max(n*74+20,4*90+20),px=150,rx=490,rw=150,rh=48,py=i=>H/n*(i+.5),ry=k=>H/4*(k+.5);
 let e='';
 live.forEach((d,i)=>RN.forEach((_,k)=>{
  const y1=py(i),y2=ry(k);
  if(d.a[k]){const ax=rx-rw/2,ay=y2+6,bx=px+27,by=y1+6;e+=`<line class="ea" x1="${ax}" y1="${ay}" x2="${bx}" y2="${by}" marker-end="url(#ma)"/><text class="lb" x="${ax+(bx-ax)*.3}" y="${ay+(by-ay)*.3-4}" text-anchor="middle">${d.a[k]}</text>`}
  if(d.r[k]){const ax=px+27,ay=y1-6,bx=rx-rw/2,by=y2-6;e+=`<line class="er" x1="${ax}" y1="${ay}" x2="${bx}" y2="${by}" marker-end="url(#mr)"/><text class="lb" x="${ax+(bx-ax)*.5}" y="${ay+(by-ay)*.5-4}" text-anchor="middle">${d.r[k]}</text>`}}));
 live.forEach((d,i)=>{e+=`<circle class="pn${dids.includes(d.id)?' dl':''}" cx="${px}" cy="${py(i)}" r="27"/><text x="${px}" y="${py(i)+4}" text-anchor="middle" style="font-weight:700">${d.id}</text>${d.name?`<text x="${px-34}" y="${py(i)+4}" text-anchor="end" style="font-size:11px">${d.name}</text>`:''}`});
 RN.forEach((r,k)=>{e+=`<rect class="rn" x="${rx-rw/2}" y="${ry(k)-rh/2}" width="${rw}" height="${rh}" rx="6"/><text x="${rx}" y="${ry(k)-3}" text-anchor="middle" style="font-weight:700">${r}</text><text x="${rx}" y="${ry(k)+13}" text-anchor="middle" style="font-size:11px">available ${av[k]} of ${S.tot[k]}</text>`});
 const rag=`<svg viewBox="0 0 ${W} ${H}" style="width:100%;max-width:${W}px"><defs>${mkr('ma','ma')}${mkr('mr','mr')}</defs>${e}</svg>`;
 /* wait-for graph: Pi -> Pj if Pi requests a resource that is not available and Pj holds it */
 const cx=170,cy=165,R=n>1?105:0,pos=live.map((_,i)=>[cx+R*Math.cos(2*Math.PI*i/n-Math.PI/2),cy+R*Math.sin(2*Math.PI*i/n-Math.PI/2)]),ed=[];
 live.forEach((d,i)=>live.forEach((o,j)=>{if(i==j)return;const ks=[0,1,2,3].filter(k=>d.r[k]>av[k]&&o.a[k]>0);if(ks.length)ed.push({i,j,ks})}));
 let w='';
 ed.forEach(x=>{const p=pos[x.i],q=pos[x.j],dx=q[0]-p[0],dy=q[1]-p[1],L=Math.hypot(dx,dy),ux=dx/L,uy=dy/L,s=[p[0]+ux*29,p[1]+uy*29],t=[q[0]-ux*32,q[1]-uy*32],m=[(s[0]+t[0])/2,(s[1]+t[1])/2],c=[m[0]-uy*34,m[1]+ux*34],bad=dids.includes(live[x.i].id)&&dids.includes(live[x.j].id);
  w+=`<path class="${bad?'ed':'ew'}" d="M${s[0]},${s[1]} Q${c[0]},${c[1]} ${t[0]},${t[1]}" marker-end="url(#${bad?'mwd':'mw'})"/><text class="lb" x="${(m[0]+c[0])/2}" y="${(m[1]+c[1])/2}" text-anchor="middle" style="font-size:11px">${x.ks.map(k=>AB[k]).join('+')}</text>`});
 live.forEach((d,i)=>{w+=`<circle class="pn${dids.includes(d.id)?' dl':''}" cx="${pos[i][0]}" cy="${pos[i][1]}" r="27"/><text x="${pos[i][0]}" y="${pos[i][1]+4}" text-anchor="middle" style="font-weight:700">${d.id}</text>`});
 const wfg=`<svg viewBox="0 0 340 330" style="width:100%;max-width:420px"><defs>${mkr('mw','mw')}${mkr('mr','mwd')}</defs>${w}</svg>`;
 const adj={},vis={};let cyc=null;ed.forEach(x=>(adj[x.i]=adj[x.i]||[]).push(x.j));
 const dfs=(u,path)=>{if(cyc)return;if(path.includes(u)){cyc=path.slice(path.indexOf(u)).concat(u);return}if(vis[u])return;vis[u]=1;(adj[u]||[]).forEach(v=>dfs(v,path.concat(u)))};
 live.forEach((_,i)=>dfs(i,[]));
 const msg=dl.length?(cyc?'Cycle found: '+cyc.map(i=>live[i].id).join(' → ')+'. Deadlock confirmed by the Work/Finish algorithm.':'Deadlocked set: '+dids.join(', ')+' (found by the Work/Finish algorithm).'):'No cycle in the wait-for graph, so no deadlock.';
 $('graphs').innerHTML=`<h3>Resource Allocation Graph (RAG)</h3><p class="sub"><b class="ok">Solid green arrow = allocation edge</b> (resource → patient, label = units held). <b class="bad">Dashed red arrow = request edge</b> (patient → resource, label = units requested). Red circle = deadlocked patient.</p><div class="sc">${rag}</div><h3>Wait-For Graph (WFG)</h3><p class="sub">An edge Pi → Pj means Pi waits for a resource currently held by Pj (label = resource). Red edges form the deadlock cycle.</p><div class="sc">${wfg}</div><p class="${dl.length?'bad':'ok'}"><b>${msg}</b></p>`}

/* ---------- Performance analysis ---------- */
function perf(){
 const o=$('perf');if(!S.P.length){o.innerHTML='<p>Add patients in section 2 first.</p>';return}
 const q=Math.max(1,+$('q').value||2),rs=Object.keys(AN).map(a=>({a,...sched(a,q)})),n=S.P.length,urg=Math.min(...S.P.map(p=>p.pr));
 rs.forEach(r=>{const u=r.ps.filter(p=>p.pr==urg);r.uw=sum(u.map(p=>p.wt))/u.length;r.th=n/r.mk});
 const bt=(k,mn=true)=>{const v=rs.map(r=>+f1(r[k]));return mn?Math.min(...v):Math.max(...v)};
 const c=(r,k,mn=true,s='')=>`<td class="${+f1(r[k])==bt(k,mn)?'bestc':''}">${f1(r[k])}${s}</td>`;
 const nm=(k,mn=true)=>rs.filter(r=>+f1(r[k])==bt(k,mn)).map(r=>AN[r.a]).join(' / ');
 const mx=Math.max(...rs.map(r=>Math.max(r.wt,r.tat)),1),gw=150;let ch='<line x1="40" y1="175" x2="'+(50+rs.length*gw)+'" y2="175" style="stroke:var(--bd)"/>';
 rs.forEach((r,i)=>{const x=50+i*gw;[[r.wt,'var(--ac)'],[r.tat,'var(--wa)']].forEach(([v,cl],j)=>{const h=v/mx*140,bx=x+j*40;ch+=`<rect x="${bx}" y="${175-h}" width="34" height="${h}" style="fill:${cl}"/><text x="${bx+17}" y="${170-h}" text-anchor="middle" style="font-size:11px">${f1(v)}</text>`});ch+=`<text x="${x+37}" y="195" text-anchor="middle">${AN[r.a]}</text>`});
 const dd=detect(),tot=S.D.length,term=S.D.filter(d=>d.st=='Terminated').length;
 o.innerHTML=`<h3>Scheduling comparison</h3><div class="sc"><table><tr><th>Algorithm<th>Avg waiting<th>Avg turnaround<th>Avg completion<th>Avg response<th>Throughput (patients/unit)<th>Staff utilization<th>Avg wait of most urgent (priority ${urg})<th>Makespan</tr>${rs.map(r=>`<tr><td><b>${AN[r.a]}${r.a=='RR'?' (q='+q+')':''}</b>${c(r,'wt')}${c(r,'tat')}${c(r,'ct')}${c(r,'rt')}${c(r,'th',false)}${c(r,'cpu',false,'%')}${c(r,'uw')}${c(r,'mk')}</tr>`).join('')}</table></div>
 <h3>Average waiting vs turnaround time</h3><div class="sc"><svg viewBox="0 0 ${50+rs.length*gw} 205" style="width:100%;max-width:${50+rs.length*gw}px">${ch}</svg></div><p class="sub"><b style="color:var(--ac)">■</b> average waiting &nbsp; <b style="color:var(--wa)">■</b> average turnaround</p>
 <h3>Waiting time per patient</h3><div class="sc"><table><tr><th>Patient<th>Priority${rs.map(r=>'<th>'+AN[r.a]).join('')}</tr>${S.P.map((p,i)=>{const mn=Math.min(...rs.map(r=>r.ps[i].wt));return`<tr><td>${lab(p)}<td>${p.pr}${rs.map(r=>`<td class="${r.ps[i].wt==mn?'bestc':''}">${r.ps[i].wt}</td>`).join('')}</tr>`}).join('')}</table></div>
 <h3>Resource utilization (%)</h3><div class="sc"><table><tr><th>Resource<th>Total units${rs.map(r=>'<th>'+AN[r.a]).join('')}</tr>${RN.map((n,k)=>`<tr><td>${n}<td>${S.tot[k]}${rs.map(r=>'<td>'+f1(r.ru[k])+'%</td>').join('')}</tr>`).join('')}</table></div>
 <h3>Deadlock impact</h3><div class="kv"><div>Patients in deadlock table<b>${tot}</b></div><div>Max processes affected<b>${S.aff}</b></div><div>Share affected<b>${tot?f1(S.aff/tot*100):0}%</b></div><div>Recovery actions<b>${S.steps}</b></div><div>Terminated<b>${term}</b></div><div>Current status<b class="${dd.dl.length?'bad':'ok'}">${tot?(dd.dl.length?'Deadlocked':'Safe'):'No data'}</b></div></div>
 <h3>Findings</h3><ul><li>Lowest average waiting time: <b>${nm('wt')}</b> (${f1(bt('wt'))}).</li><li>Lowest average turnaround time: <b>${nm('tat')}</b> (${f1(bt('tat'))}).</li><li>Best average response time: <b>${nm('rt')}</b> (${f1(bt('rt'))}).</li><li>The most urgent patients (priority ${urg}) wait least under <b>${nm('uw')}</b> (${f1(bt('uw'))} time units on average).</li><li>${tot?(S.aff?`Deadlock affected ${S.aff} of ${tot} patients; ${dd.dl.length?'it is still unresolved, so run more recovery steps.':S.steps?'it was resolved after '+S.steps+' recovery action(s).':'none is present now.'}`:'No deadlock has occurred in the current resource table.'):'No deadlock data yet: load the scenario in section 4.'}</li><li>Trade-offs: SJF and SRTF minimise average waiting time (SRTF is optimal when arrivals differ), Priority (especially preemptive) favours urgent cases but can starve the least urgent, and Round Robin improves response time at the cost of longer turnaround.</li></ul>`}

function qv(){$('ql').style.display=$('alg').value=='RR'?'':'none'}
rT();sample();rD();perf();qv();
</script></main></body></html>