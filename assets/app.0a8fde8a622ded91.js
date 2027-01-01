'use strict';
const $ = s => document.querySelector(s);
const esc = s => String(s).replace(/[&<>"']/g, ch => ({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[ch]));
const paths = {
  search:'<circle cx="10.6" cy="10.6" r="7.3"/><path d="m16 16 5 5"/>',
  folder:'<path d="M3 18V6a2 2 0 0 1 2-2h5l2 2.5h7a2 2 0 0 1 2 2V18a2 2 0 0 1-2 2H5a2 2 0 0 1-2-2Z"/>',
  open:'<path d="M2.5 18V6a2 2 0 0 1 2-2H10l2 2h6a2 2 0 0 1 2 2v1M3 19l2-8h17l-2 8H3Z"/>',
  help:'<circle cx="12" cy="12" r="9.3"/><path d="M9.5 9a2.55 2.55 0 1 1 4.25 2C12.6 12 12 12 12 13.75M12 17h.01"/>',
  fold:'<path d="m7 4 5 5 5-5M7 20l5-5 5 5"/>',arrow:'<path d="m9 5 7 7-7 7"/>',
  next:'<path d="M4 12h16m-7-7 7 7-7 7"/>',back:'<path d="M20 12H4m7-7-7 7 7 7"/>',
  menu:'<path d="M3 6h18M3 12h18M3 18h18"/>',close:'<path d="m6 6 12 12M18 6 6 18"/>',
  book:'<path d="M12 6C9 4 6 4 2 4v14c4 0 7 0 10 2 3-2 6-2 10-2V4c-4 0-7 0-10 2v14"/>',
  branch:'<circle cx="6" cy="5" r="2.5"/><circle cx="6" cy="19" r="2.5"/><circle cx="18" cy="7" r="2.5"/><path d="M6 7.5v9m0-1c7 0 12-1 12-6"/>',
  copy:'<rect x="8" y="8" width="13" height="13" rx="2"/><path d="M15 5V3H3v12h2"/>',
  download:'<path d="M12 3v12m-5-5 5 5 5-5M4 15v5h16v-5"/>',
  pending:'<circle cx="12" cy="12" r="9.5"/><path d="M12 8v8m-4-4h8"/>',
};
function icon(id,size=18){
  return `<svg width="${size}" height="${size}" viewBox="0 0 24 24" stroke-width="1.8" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true">${paths[id]}</svg>`;
}
document.querySelectorAll('[data-icon]').forEach(el=>el.innerHTML=icon(el.dataset.icon,19));
const page=$('#page'), popup=$('#popup'), tree=$('#tree');
const fmt = n => n.toLocaleString('zh-CN');
const link=(path,label,attr='')=>`<a href="#/${path}" ${attr}>${label}</a>`;
const btn=(action,body,cls='',extra='')=>`<button class="${cls}" data-act="${action}" ${extra}>${body}</button>`;
let db,topics,items,stages,subjects,chapters,ids,route,topicKey,question,token=0;
let noticeTimer,backAfter='',mode='all';
const expanded=new Set(),opened=new Set();
const siblings={},families={},cache=new Map(),scrolls=new Map();
const family=q=>items[items[q].core].prior||items[q].core;
const isCore=q=>items[q].core===q;
function toast(msg){
  const box=$('#toast'); box.textContent=msg; box.hidden=false;
  clearTimeout(noticeTimer);noticeTimer=setTimeout(()=>box.hidden=true,2700);
}
function unpack(s){
  return inflate(Uint8Array.from(atob(s),c=>c.charCodeAt(0)));
}
function inflate(data){
  return new Response(new Blob([data]).stream().pipeThrough(new DecompressionStream('gzip'))).json();
}
function chapter(k){
  if(!cache.has(k)){
    if(cache.size>=4)cache.delete(cache.keys().next().value);
    cache.set(k,unpack(chapters[k]));
  }
  return cache.get(k);
}
function summary(list){
  const cores=list.filter(isCore).length;
  return {cores,variants:list.length-cores};
}
function groupSize({cores,variants}){
  return fmt(cores)+' 道核心题'+(variants?'<span>·</span>'+fmt(variants)+' 道变式':'');
}
// 正文按归档编号读取，同一题的多个教学入口共用一份内容。
const outline=Object.create(null), bySubject=Object.create(null), placements=new Map();
const unique=rows=>Array.from(new Set(rows));
const subjectOrder=()=>Object.keys(delivery.home.subjects);
const inReading=k=>outline[k]?.subjects[0]===db.learning.reading;
// 只有被拆到多个教学入口的归档章 K 才只按编号检索。G 分组本身就是教学入口。
const isArchiveIndex=k=>Object.hasOwn(topics,k)&&!Object.hasOwn(db.learning.entries,k);
const course=new Map(),courseLists=new Map(),missingPackages=[];
function groupInStage(s,sub,id=''){
  return courseLists.get([s,sub,id].join('/'))||[];
}
function buildStages(){
  for(const [s,areas] of Object.entries(db.stageIndex)){
    for(const [sub,leaves] of Object.entries(areas)){
      for(const [leaf,cores] of Object.entries(leaves)){
        for(const core of cores)course.set(core,{s,sub,leaf});
        if(s==='reading')continue;
        const list=cores.flatMap(q=>[q,...groupMates(q)]);
        for(const q of list)if(!items[q].download&&!items[q].hasAssessment)missingPackages.push(q);
        for(const id of ['',...studyTrail(leaf,sub)]){
          const key=[s,sub,id].join('/');
          if(!courseLists.has(key))courseLists.set(key,[]);
          courseLists.get(key).push(...list);
        }
      }
    }
  }
}
const gapKeys=[];
const isPath=(path,base)=>path===base||path?.startsWith(base+'/');
function learningPath(code,via){
  const prefix=code[0]==='N'?'node/':code[0]==='G'?'group/':'topic/';
  const groups=outline[code].subjects;
  return prefix+code+(via&&via!==groups[0]&&groups.includes(via)?'/'+via:'');
}
function learningKey(path){
  const [kind,id]=(path||'').split('/');
  if(Object.hasOwn(outline,id)&&learningPath(id).split('/')[0]===kind)return id;
}
function viaSubject(code,path=route){
  const via=path?.split('/')[2],groups=outline[code].subjects;
  return groups.includes(via)?via:groups[0];
}
function studyTrail(code,sub){
  const trail=outline[code].trail.slice(),parents=db.learning.parents[sub];
  while(parents?.[trail[0]])trail.unshift(parents[trail[0]]);
  return trail;
}
function studyTerms(code,sub){
  const path=studyTrail(code,sub);
  const full=[subjects[sub],...path.map(k=>outline[k].name)].join('');
  return [full,...path.flatMap(k=>[outline[k].name,...outline[k].aliases])];
}
function catalogue(){
  const tree=db.learning;
  const directory=new Set(Object.values(db.directory).flat());
  Object.assign(bySubject,tree.subjects);
  function aggregate(e){
    e.list=unique(e.children.flatMap(id=>outline[id].list));
    e.gaps=unique(e.children.flatMap(id=>outline[id].gaps));
  }
  function visit(code,k,t,trail,areas){
    const n=tree.nodes[code]||t;
    const e=outline[code]={name:tree.headings[code]||n.name,k,stage:t.stage,subjects:areas,
      trail:[...trail,code],check:n.check||'',need:n.need||'',children:n.children||tree.roots[code]||[],
      aliases:[...(n.aliases||n.keywords||[]),...(tree.headings[code]?[n.name]:[])],deferred:tree.deferred.includes(code)};
    if(e.children.length){
      for(const child of e.children)visit(child,k,t,tree.entrances[child]?[]:e.trail,tree.entrances[child]||areas);
      aggregate(e);
    }else{
      e.list=(n.cores||[]).flatMap(q=>{
        const keys=placements.get(q)||[];
        keys.push(code);placements.set(q,keys);
        return [q,...groupMates(q)];
      });
      e.gaps=e.need?[code]:[];
      if(e.need&&areas[0]!==tree.reading)gapKeys.push(code);
    }
  }
  for(const [k,t] of Object.entries(topics))visit(k,k,t,[],tree.entrances[k]||[t.parent]);
  for(const [k,t] of Object.entries(tree.supplements))visit(k,k,t,[],t.subjects);
  function gather(code){
    if(outline[code])return;
    const g=tree.groups[code];
    for(const child of g.children)gather(child);
    const e=outline[code]={k:code,name:g.name,subjects:[g.subject],children:g.children,
      aliases:g.aliases||[],trail:[code],check:g.check,stage:null};
    aggregate(e);
  }
  for(const key of Object.keys(tree.groups))gather(key);
  // 只把算法精选带到它实际指向的方法及其上级。同一题也可在别的分支训练另一种判断。
  for(const g of db.algorithms){
    const names=new Set();
    for(const id of tree.guides[g.skill]){
      for(const code of outline[id].trail)names.add(code);
      for(const [q] of g.picks){
        for(const key of placements.get(q)){
          const trail=outline[key].trail;
          if(trail.includes(id))for(const code of trail)names.add(code);
        }
      }
    }
    for(const id of names)(outline[id].algorithms??=[]).push(g);
  }
  for(const [id,e] of Object.entries(outline)){
    if(inReading(id))continue;
    if(isArchiveIndex(id)){
      searchData.push({id,name:e.name,path:learningPath(id),type:'folder',hint:'原编号索引',key:normal(id),knowledge:true});
      continue;
    }
    const [sub]=e.subjects,former=tree.nodes[id]?.former||[];
    const labels=studyTrail(id,sub).map(x=>outline[x].name);
    const hints=[subjects[sub],...labels.slice(0,-1)];
    if(e.need)hints.unshift('待补核心题');
    if(e.deferred)hints.unshift('暂缓收题');
    const trailWords=unique(e.subjects.flatMap(area=>studyTerms(id,area)));
    searchData.push({id,name:e.name,path:learningPath(id),type:e.children.length?'folder':e.need?'pending':'branch',
      hint:hints.join(' › '),key:normal([id,...trailWords,...former].join('|')),aliases:e.aliases,former,
      directory:directory.has(id),knowledge:true});
  }
  for(const sub of subjectOrder()){
    const aliases=db.subjectAliases[sub]||[];
    searchData.push({id:sub,name:subjects[sub],path:'subject/'+sub,hint:'全部阶段',type:'open',
      key:normal([sub,subjects[sub],...aliases].join('|')),aliases,knowledge:true});
  }
  if(gapKeys.length)searchData.push({id:'gaps',name:'待补核心题',path:'gaps',hint:gapKeys.length+' 个练习目标',
    type:'pending',key:'待补清单|待补核心题|空缺|缺题|命题方向|投稿说明|建议与投稿',knowledge:true});
}
function leafIds(ks){return unique(ks.flatMap(k=>outline[k].list));}
function gapIds(ks){return unique(ks.flatMap(k=>outline[k].gaps));}
function title(k){return inline(outline[k].name);}
function trailFor(code,via,include=true){
  const path=studyTrail(code,via);
  return [link('subject/'+via,esc(subjects[via])),
    ...(include?path:path.slice(0,-1)).map(key=>link(learningPath(key,via),title(key)))];
}

function subjectRow(sub){
  const open=opened.has(sub),active=route==='subject/'+sub;
  return `<div class="tree-row ${active?'selected':''}">
    ${caret(sub,subjects[sub])}
    ${link('subject/'+sub,esc(subjects[sub]),active?'aria-current="page"':'')}
  </div>`+(open?navRows(bySubject[sub],sub,0):'');
}
function caret(key,name){
  const open=opened.has(key);
  return btn('expand',icon('arrow',14),'caret '+(open?'down':''),
    `data-id="${key}" aria-expanded="${open}" aria-label="${open?'收起':'展开'}${esc(name)}"`);
}
function navRows(keys,sub,depth){
  return keys.map(code=>{
    const entry=outline[code],key=sub+'-'+code;
    const open=opened.has(key),branch=entry.children.length>0;
    const path=learningPath(code,sub);
    const active=path===(question?questionPath(question):route);
    return `<div class="tree-row tw ${active?'selected':''}" style="--depth:${Math.min(depth,8)}">
      ${branch?caret(key,entry.name):'<i class="twig"></i>'}
      ${link(path,`<span>${title(code)}</span><small${entry.need?' class="needText"':''}>${entry.list.length||(entry.deferred?'暂缓':'待补')}</small>`,active?'aria-current="page"':'')}
    </div>`+(branch&&open?navRows(entry.children,sub,depth+1):'');
  }).join('');
}
// 学科快捷入口只引用知识表，完整路径和题号仍由知识树给出。
function topSubjects(){
  const common=['K0002','K0009','K0018','K0100','K0004','K0003','K0005','K0006','K0007','K0029'];
  $('#subjects').innerHTML=link('','总览')+common.filter(k=>Object.hasOwn(subjects,k)).map(k=>
    link('subject/'+k,esc(subjects[k]))).join('')+link('subjects','全部学科'+icon('arrow',13));
}
function nav(){
  const source=question?questionPath(question):route,code=learningKey(source);
  const area=code?'subject/'+viaSubject(code,source):source;
  const current=isPath(route,'gaps')?'gaps':isPath(route,'algorithms')?'algorithms':
    isPath(route,'stage')?'stages':route;
  const shortcut=current==='stages'?current:code||isPath(route,'subject')?'subjects':current;
  for(const a of document.querySelectorAll('.navlinks a,.tools a,.toplinks a')){
    const active=a.hash==='#/'+(a.closest('#subjects')?area:a.closest('#shortcuts')?shortcut:current);
    a.classList.toggle('active',active);
    if(active)a.setAttribute('aria-current','page');
    else a.removeAttribute('aria-current');
  }
  tree.innerHTML=Object.entries(delivery.home.sections).map(([name,keys])=>
    `<div class="treeGroup"><div class="treeHeading">${esc(name)}</div>${keys.map(subjectRow).join('')}</div>`).join('');
  revealSelection();
}
function revealSelection(){
  const selected=tree.querySelector('.selected');
  if(selected&&tree.clientHeight){
    const target=selected.getBoundingClientRect(),bound=tree.getBoundingClientRect();
    if(target.bottom>bound.bottom||target.top<bound.top)
      tree.scrollTop+=target.top-bound.top-Math.min(110,bound.height/3);
  }
}
// 标题跳转不修改题目路由，浏览器后退仍回到进入这道题的分支。
const toc=$('#toc');
let sections=[],frame=0,jumpTarget=null;
function refreshContents(){
  jumpTarget=null;
  const forks=page.querySelectorAll('.fork');
  const branches=forks.length>5;
  const selector='h2:not(details h2),article h3'+(branches?',.fork':'');
  sections=Array.from(page.querySelectorAll(selector));
  if(question&&readerTab==='code')sections.unshift(page.querySelector('article'));
  if(!sections.length||(sections.length===1&&route)){
    toc.hidden=true;toc.replaceChildren();return;
  }
  const rows=sections.map((el,i)=>{
    const label=el.matches('article')?'参考代码':(el.querySelector('.forkMain strong')||el).innerHTML;
    return btn('jump',label,el.matches('h3')?'subhead':'',`data-pos="${i}"`);
  }).join('');
  toc.innerHTML=`<strong>目录</strong><div class="tocList">${rows}</div>`;
  toc.hidden=false;
  trackSection();
}
function jumpTo(el){
  if(!el)return;
  if(!el.matches('a,button'))el.tabIndex=-1;
  el.focus({preventScroll:true});
  el.scrollIntoView({block:'start'});
  jumpTarget={index:sections.indexOf(el),top:window.scrollY};
  trackSection();
}
function trackSection(){
  if(frame||toc.hidden)return;
  frame=requestAnimationFrame(()=>{
    frame=0;
    if(!toc.clientHeight||!sections.length)return;
    const line=$('.top').getBoundingClientRect().bottom+32;
    let selected=0;
    for(let i=1;i<sections.length&&sections[i].getBoundingClientRect().top<=line;i++)selected=i;
    if(jumpTarget&&Math.abs(window.scrollY-jumpTarget.top)>1)jumpTarget=null;
    if(jumpTarget&&jumpTarget.index>=0)selected=jumpTarget.index;
    else if(window.scrollY>0&&window.scrollY+innerHeight>=document.documentElement.scrollHeight-1)
      selected=sections.length-1;
    const prev=toc.querySelector('[aria-current]'),next=toc.querySelector(`[data-pos="${selected}"]`);
    if(!next||prev===next)return;
    prev?.removeAttribute('aria-current');
    next.setAttribute('aria-current','location');
    const box=next.getBoundingClientRect(),bounds=toc.getBoundingClientRect();
    if(box.bottom>bounds.bottom||box.top<bounds.top)
      toc.scrollTop+=box.top-bounds.top-toc.clientHeight/3;
  });
}

function reveal(path){
  const code=learningKey(path);
  if(code){
    const sub=viaSubject(code,path);
    opened.add(sub);
    for(const ancestor of studyTrail(code,sub))opened.add(sub+'-'+ancestor);
  }else if(path?.startsWith('subject/'))opened.add(path.split('/')[1]);
}
const primaryLeaf=q=>course.get(items[q].core).leaf;
function studyRoot(q){
  return outline[primaryLeaf(q)].trail[0];
}
function questionPath(q){
  const source=learningKey(backAfter);
  if(source&&outline[source].list.includes(q)){
    const leaf=placements.get(items[q].core).find(x=>studyTrail(x,viaSubject(source,backAfter)).includes(source));
    if(leaf)return learningPath(leaf,viaSubject(source,backAfter));
  }
  if(backAfter?.startsWith('algorithms/')){
    const algorithm=db.algorithms.find(g=>algorithmPath(g)===backAfter);
    const key=algorithm&&algorithmFocus(algorithm,items[q].core);
    const leaf=key&&placements.get(items[q].core).find(id=>outline[id].trail.includes(key));
    if(leaf)return learningPath(leaf);
  }
  return learningPath(primaryLeaf(q));
}
function alsoStudy(q){
  const paths=placements.get(items[q].core);
  const code=learningKey(questionPath(q));
  const links=paths.filter(key=>key!==code&&!inReading(key)).map(key=>
    link(learningPath(key),[esc(subjects[viaSubject(key,'')]),...studyTrail(key,viaSubject(key,'')).map(title)].join(' › ')));
  return links.length?`<details class="paths"><summary>还可以从这些知识点练习 · ${links.length}</summary>${links.join('')}</details>`:'';
}

function crumbs(list){
  return `<div class="crumbs">${[link('','总览'),...list].join(icon('arrow',13))}</div>`;
}
function notFound(label,go=''){return `<div class="empty"><p>${label}</p>${go}</div>`;}
function setTitle(x){document.title=x+' · OI 开放题库';}
const examples={
  1:'变量、分支、循环、数组、函数',
  2:'枚举、排序、二分、搜索、基础 DP',
  3:'图论、数据结构、树上 DP',
  4:'网络流、计算几何、进阶数据结构',
  5:'多项式、动态树、组合计数'
};
function subjectIndex(){
  return Object.entries(delivery.home.sections).map(([label,keys])=>
    `<div><dt>${esc(label)}</dt><dd>${keys.map(k=>link('subject/'+k,esc(subjects[k]))).join('')}</dd></div>`).join('');
}
function stageTable(){
  return `<div class="overview">
    <div class="stageRow labels"><span>阶段</span><span>核心题</span><span>变式</span><i></i></div>
    ${delivery.home.rows.map(([s,cores,variants])=>link('stage/'+s,
      `<div class="stageLead"><strong>${esc(stages[s])}</strong><small>${examples[s]||''}</small></div>
      <span>${fmt(cores)}</span><span>${fmt(variants)}</span><i class="go">${icon('arrow',15)}</i>`,
      'class="stageRow"')).join('')}
  </div>`;
}
function homeTable(data){
  setTitle('题库总览');
  const {quark,quark_code}=delivery.mirrors;
  const packages=selfTest&&quark?
    `<a href="${esc(quark)}" target="_blank" rel="noopener noreferrer" title="在夸克网盘按题号查找">评测数据</a>`+
    (quark_code?`<span>提取码 <code>${esc(quark_code)}</code></span>`:''):'';
  page.innerHTML=`<div class="home">
    <h1>题库总览</h1>
    <p class="intro">共 ${fmt(data.total)} 道题，含 ${fmt(data.cores)} 道核心题和 ${fmt(data.variants)} 道变式。</p>
    <div class="lineLinks">
      ${link('prelim','初赛基础')}${link('algorithms','算法索引')}${link('gaps','待补清单')}
      ${selfTest?packages+link('license','许可与署名'):link('data',icon('download',15)+'数据下载')}
    </div>
    <div class="section"><h2>学习阶段</h2></div>
    ${stageTable()}
    <p class="note">每组题只列入一个阶段。初赛相关的 ${fmt(data.archive)} 道题另存，可按题号或题名检索。</p>
    <div class="section"><h2>学科索引</h2>${link('subjects','全部学科 '+icon('next',14),'class="resume"')}</div>
    <dl class="subjectIndex">${subjectIndex()}</dl>
  </div>`;
}
function viewStages(){
  setTitle('学习阶段');
  page.innerHTML=crumbs(['学习阶段'])+`<h1>学习阶段</h1>
    <p class="intro">按先修知识选阶段，再按专题展开。同一核心题和它的变式放在一起，每组只出现一次。</p>
    ${stageTable()}<p class="return">${link('prelim','初赛基础 '+icon('next',14))}</p>`;
}
function viewPrelim(){
  setTitle('初赛基础');
  page.innerHTML=crumbs(['初赛基础'])+'<div class="reader prelim"><h1>初赛基础</h1><article>'+markdown(db.reading)+'</article></div>';
}
function coursePath(s,sub='',key=''){
  return 'stage/'+s+(sub?'/'+sub:'')+(key?'/'+key:'');
}
function directStage(s){
  const areas=Object.keys(db.stageIndex[s]);
  return areas.length===1&&stages[s]===subjects[areas[0]]?areas[0]:'';
}
function stageTrail(s,sub='',leaf=''){
  const trail=[link('stages','学习阶段'),link(coursePath(s),esc(stages[s]))];
  if(sub&&sub!==directStage(s))trail.push(link(coursePath(s,sub),esc(subjects[sub])));
  if(leaf)for(const key of studyTrail(leaf,sub))trail.push(link(coursePath(s,sub,key),title(key)));
  return trail;
}
function viewStage(s,area,key){
  const sub=area||directStage(s);
  const top=!sub,all=top?Object.keys(db.stageIndex[s]):key?outline[key].children:bySubject[sub];
  const list=top?all.flatMap(k=>groupInStage(s,k)):groupInStage(s,sub,key);
  const children=all.filter(k=>(top?groupInStage(s,k):groupInStage(s,sub,k)).length);
  const label=key?outline[key].name:top?stages[s]:subjects[sub];
  const where=stageTrail(s,sub,key);
  setTitle(label);
  const first=s==='1'&&!key;
  const broader=key?link(learningPath(key,sub),'完整知识点 '+icon('next',13),'class="resume"'):
    sub?link('subject/'+sub,'全部阶段 '+icon('next',13),'class="resume"'):'';
  page.innerHTML=crumbs([...where.slice(0,-1),inline(label)])+
    `<div class="topichead"><div><h1>${inline(label)}</h1>
      <p>${groupSize(summary(list))}</p></div>${broader}</div>
      ${first?'<p class="nodeAlso">计算机组成、网络和竞赛常识见 '+link('prelim','初赛基础','class="inlineLink"')+'。</p>':''}
      ${key&&outline[key].check?`<p class="nodePrompt">${inline(outline[key].check)}</p>`:''}
      ${children.length?'<div class="forks panel">'+children.map(k=>{
        const group=top?groupInStage(s,k):groupInStage(s,sub,k);
        const hint=top?bySubject[k].filter(id=>groupInStage(s,k,id).length).slice(0,4).map(title).join(' · '):branchHint(k,id=>groupInStage(s,sub,id).length);
        return fork(top?coursePath(s,k):coursePath(s,sub,k),top?esc(subjects[k]):title(k),group,hint);
      }).join('')+'</div>':qList(list)}
    `;
}
function tag(q){
  return isCore(q)?'<em class="role">核心</em>':'<em class="role alt">变式</em>';
}
const groupMates=q=>siblings[items[q].core].filter(x=>!isCore(x));
const nameLink=q=>link('q/'+q,esc(items[q].name));
const tab=(v,s,n,chosen)=>btn('tab',s+(n==null?'':`<span>${n}</span>`),chosen===v?'chosen':'',`data-value="${v}" aria-pressed="${chosen===v}"`);
const topicLink=k=>link(learningPath(k),title(k),'class="otherTopic"');
// 网盘只给出整批目录的入口。题名、文件名、大小和校验值均来自本版本的题卡。
const delivery=JSON.parse($('#distribution').textContent);
const hosted=delivery.mode==='pages';
const selfTest=delivery.scope==='self_test';
// 站点首页只依赖入口中的统计，第一次选题才读取索引。离线文件始终零请求。
let catalogPromise,libraryPromise,indexReady=false;
async function readAsset(key,digest){
  const url=`assets/${key}.${digest}.bin`;
  const response=await fetch(url,{credentials:'same-origin',redirect:'error'});
  if(!response.ok)throw new Error(`${url} HTTP ${response.status}`);
  const bytes=await response.arrayBuffer();
  if(globalThis.crypto?.subtle){
    const hash=new Uint8Array(await crypto.subtle.digest('SHA-256',bytes));
    const tag=Array.from(hash.slice(0,8),x=>x.toString(16).padStart(2,'0')).join('');
    if(tag!==digest)throw new Error('静态资源版本不一致 '+url);
  }
  return inflate(bytes);
}
function mathLibrary(){
  if(libraryPromise)return libraryPromise;
  const load=(el,url)=>new Promise((resolve,reject)=>{
    el.onload=resolve;
    el.onerror=()=>{el.remove();reject(new Error('缺少公式资源 '+url));};
    if(el.tagName==='LINK'){el.rel='stylesheet';el.href=url;}
    else el.src=url;
    document.head.append(el);
  });
  const css='assets/katex.min.css';
  libraryPromise=Promise.all([
    load(document.createElement('link'),css),
    load(document.createElement('script'),delivery.katex)
  ]).catch(err=>{libraryPromise=null;throw err;});
  return libraryPromise;
}
function ensureCatalog(){
  if(!catalogPromise)catalogPromise=loadCatalog().then(()=>{indexReady=true;}).catch(err=>{
    catalogPromise=null;throw err;
  });
  return catalogPromise;
}
function hostedFiles(q){
  const key='read/'+q.slice(1,4)+'/'+q;
  if(!cache.has(key)){
    if(cache.size>=12)cache.delete(cache.keys().next().value);
    const task=readAsset(key,items[q].body).catch(err=>{
      if(cache.get(key)===task)cache.delete(key);
      throw err;
    });
    cache.set(key,task);
  }
  return cache.get(key);
}
function firstVisit(){
  return hosted&&!location.hash.replace(/^#\/?/,'')&&!indexReady;
}
function previewHome(){
  db={snapshot:delivery.snapshot};
  ({subjects,stages}=delivery.home);
  route='';
  topSubjects();
  nav();
  homeTable(delivery.home);
}
function dataLocation(q){
  const subject=course.get(items[q].core).sub;
  return subject+'-'+subjects[subject]+'/'+q+'-data.zip';
}
function localPackage(q,label,cls){
  return `<a class="${cls}" href="problems/${q.slice(1,4)}/${q}/data.zip" download="${q}-data.zip">${label}</a>`;
}
function hasMirror(){
  const {google_drive,quark}=delivery.mirrors;
  return !!(google_drive||quark);
}
function fileSize(n){
  return n<1048576?Math.ceil(n/1024)+' KiB':n<1073741824?(n/1048576).toFixed(1)+' MiB':(n/1073741824).toFixed(2)+' GiB';
}
function mirrorLinks(){
  const {google_drive,quark,quark_code}=delivery.mirrors;
  const rows=[['Google 云端硬盘',google_drive],['夸克网盘',quark]];
  return `<div class="mirrors">${rows.map(([name,url])=>url?
    `<a href="${esc(url)}" class="secondary" target="_blank" rel="noopener noreferrer" referrerpolicy="no-referrer">${name} ${icon('next',15)}</a>`:
    `<span class="unavailable">${name}<small>待开放</small></span>`).join('')}
    ${quark&&quark_code?`<span>夸克提取码 <code>${esc(quark_code)}</code></span>`:''}</div>`;
}
function dataSearch(){
  const input=$('#dataQuery');
  if(!input)return;
  const term=normal(input.value);
  const rows=dataList().filter(q=>!term||normal(q+'|'+items[q].name+'|'+dataLocation(q)).includes(term));
  const exact=rows.filter(q=>normal(q)===term);
  const result=exact.length?exact:rows;
  const id=term.toUpperCase();
  $('#dataCount').textContent=!term?'输入题号、题名或学科，查找对应的数据包。':
    result.length?`找到 ${result.length} 道题`+(result.length>12?'，显示前 12 道':''):
    Object.hasOwn(items,id)?`${id}《${items[id].name}》暂无数据包。`:'未找到匹配的数据包。';
  $('#dataRows').innerHTML=term?result.slice(0,12).map(q=>{
    const a=items[q].download;
    return `<div class="dataRow">
      <div>${link('q/'+q,esc(items[q].name),'class="inlineLink"')} <small>${q} · ${fileSize(a.size)}</small></div>
      <div class="where"><code>${esc(dataLocation(q))}</code>${btn('filename','复制文件名','textbtn',`data-q="${q}"`)}
      ${hosted?'':localPackage(q,'下载数据包','inlineLink')}</div>
      <small>SHA-256　<code>${a.sha256}</code></small></div>`;
  }).join(''):'';
}
function viewLicense(){
  setTitle('许可与署名');
  const files=Object.keys(db.licenses).map((name,i)=>
    `<details><summary>${esc(name)}</summary>
      ${btn('license',icon('download',15)+' 保存文件','textbtn',`data-id="${i}"`)}
      <pre style="white-space:pre-wrap;overflow-wrap:anywhere">${esc(db.licenses[name])}</pre></details>`
  ).join('');
  page.innerHTML=crumbs(['许可与署名'])+`<div class="reader prelim"><h1>许可与署名</h1>
    <article><p>《OI 开放训练题库》 · 春待SpringWait · ${esc(db.snapshot)}</p>
    <p>题面、原创样例、题解文字和知识树采用 CC BY-SA 4.0。分享时请保留署名、许可和来源，标明改动。公开分享改编内容时须按相同方式共享。</p>
    <p>标程、题解中的实现和网站代码采用 MIT。分发代码时请保留版权和许可声明。KaTeX 和字体保留原许可。</p>
    <p>本版供阅读和自测，未附评测包。${link('gaps/data','查看待补评测数据','class="inlineLink"')}</p>
    <h2>署名与许可全文</h2>${files}</article></div>`;
}
function viewData(id){
  if(selfTest){viewLicense();return;}
  setTitle('数据下载');
  const ready=dataList(),bytes=ready.reduce((n,q)=>n+items[q].download.size,0);
  const q=Object.hasOwn(items,id)&&items[id].download?id:'';
  const action=!hosted?'点击搜索结果中的「下载数据包」。若浏览器只显示 data.zip，可用「复制文件名」按题号另存。':
    hasMirror()?'核对版本，在网盘按文件名查找。':'网盘开放后，按版本和文件名查找。';
  page.innerHTML=crumbs(['数据下载'])+
    `<h1>数据下载</h1>
    <p class="intro">共 ${ready.length} 份数据，合计 ${fileSize(bytes)}。按主学科分目录，每道题一个 ZIP 文件。</p>
    ${mirrorLinks()}
    <p class="quiet">${hasMirror()?'任选可用的网盘，进入与本页相同的版本目录。':hosted?'目前可查文件名和校验值，网盘尚未开放。':'本地下载需保留与网页同级的 problems 目录。'} 版本 <code>${esc(db.snapshot)}</code></p>
    <h2 class="cross">查找单题数据</h2>
    <div class="gapSearch"><input type="search" id="dataQuery" placeholder="输入题号、题名或学科" aria-label="查找单题数据" autocomplete="off" value="${q}"></div>
    <p id="dataCount" class="quiet" aria-live="polite"></p><div id="dataRows"></div>
    <p class="quiet">${action}</p>`;
  dataSearch();
}
const dataList=()=>ids.filter(q=>items[q].download);
function qRow(q,kids=[],nested=false){
  const it=items[q],active=expanded.has(q);
  const label=`<a class="qtitle" href="#/q/${q}"><span class="qid">${q}</span><strong>${esc(it.name)}</strong></a>`;
  const other=kids.length?btn('variants',icon('branch',14)+kids.length+' 道变式'+icon('arrow',13),
    'children '+(active?'down':''),`data-q="${q}" aria-expanded="${active}"`):
    isCore(q)?'':nameLink(it.core);
  return `<div class="qrow${nested?' nested':''}">${label}${tag(q)}<div class="other">${other}</div></div>`;
}
function qList(list){
  const shown=new Set(list);
  let rows='';
  for(const q of list){
    if(!isCore(q)&&shown.has(items[q].core))continue;
    const kids=isCore(q)?groupMates(q).filter(x=>shown.has(x)):[];
    rows+=qRow(q,kids);
    if(expanded.has(q))rows+=kids.map(x=>qRow(x,[],true)).join('');
  }
  return `<div class="panel questions">
    <div class="qrow labels"><span>题目</span><span>类型</span><span>同组练习</span></div>${rows}</div>`;
}
function replayHill(seed,heat,period,step){
  const costs=[8,3,5,0,7];
  let s=seed,x=1,best=3,at=0,trail=[3],event='两次搜索都从位置 2 出发。';
  for(let i=1;i<=step;i++){
    s^=s<<13;s^=s>>>17;s^=s<<5;
    const dir=s&1?1:-1,t=Math.max(1,heat-Math.floor((i-1)/period)),u=s>>>12;
    const y=x+dir,d=costs[y]-costs[x],h=Math.ceil(d/t);
    event=`温度 ${t}，向${dir>0?'右':'左'}走。`;
    if(costs[y]===undefined)event+='越界，留在原位。';
    else{
      const accept=d<=0||(h<=20&&u<2**(20-h));
      event+=d<=0?'代价没有上升，接受。':
        `代价上升 ${d}，抽样值 ${u} ${accept?'<':'≥'} ${2**(20-h)}，${accept?'接受':'拒绝'}。`;
      if(accept)x=y;
    }
    if(costs[x]<best){best=costs[x];at=i;}
    trail.push(costs[x]);
  }
  // 起点两侧都比起点高，贪心始终留在位置 2。
  return {greedy:costs[1],cur:costs[x],at,best,event,trail};
}
function hillLab(){
  return `<details class="hill"><summary>动手试一试　贪心和退火会停在同一个位置吗？</summary>
    <div class="hillBody"><p>用${link('q/Q024001','《翻过第一道坡》')}的第一组样例，沿着 8、3、5、0、7 这条路，从代价 3 出发。两个方向都是上坡。拖动步数，观察退火怎样走出低点。</p>
    <div class="hillOptions">
      <label>种子 <input id="hillSeed" type="number" min="1" max="4294967295" value="1" required></label>
      <label>初温 <input id="hillTemp" type="number" min="1" max="1000000" value="5" required></label>
      <label>每隔 <input id="hillPeriod" type="number" min="1" max="1000000" value="3" required> 步降一度</label>
      <button type="button" id="hillReset">恢复样例</button>
    </div>
    <div id="hillPlot"></div>
    <label class="hillSeek">第 <output id="hillAt" for="hillStep">12</output> 步<input type="range" id="hillStep" value="12" min="0" max="12"></label>
    <div id="hillEvent" aria-live="polite"></div></div>
  </details>`;
}
function drawHill(){
  const inputs=['#hillSeed','#hillTemp','#hillPeriod'].map($);
  const step=Number($('#hillStep').value);
  $('#hillAt').textContent=step;
  if(inputs.some(el=>!el.validity.valid)){
    $('#hillPlot').textContent='';
    $('#hillEvent').textContent='请输入正整数。种子最大为 4294967295，初温和降温间隔最大为 1000000。';
    return;
  }
  const {greedy,cur,at,best,event,trail}=replayHill(...inputs.map(el=>el.valueAsNumber),step);
  const xy=(v,i)=>`${27+36*i},${113-12*v}`;
  const dots=trail.map((v,i)=>`<circle cx="${27+36*i}" cy="${113-12*v}" r="${i===step?4.5:2.5}" fill="var(--accent)"/>`).join('');
  $('#hillPlot').innerHTML=`<div class="hillKey"><span>贪心 ${greedy}</span><b>退火 ${cur}</b>最低 ${best}（首次在第 ${at} 步）</div>
    <svg viewBox="0 0 478 141" role="img" aria-label="横轴为步数，纵轴为代价，退火轨迹 ${trail.join('、')}">
     ${[0,3,5,7,8].map(v=>`<path d="M27 ${113-12*v}h432" stroke="var(--line)"/><text x="9" y="${117-12*v}">${v}</text>`).join('')}
     ${[0,2,4,6,8,10,12].map(i=>`<text x="${27+36*i}" y="134" text-anchor="middle">${i}</text>`).join('')}
     <polyline fill="none" points="${trail.map(xy).join(' ')}" stroke="var(--accent)" stroke-width="2.4" stroke-linejoin="round"/>
     <path d="M27 77h${36*step}" stroke="var(--muted)" stroke-width="2" stroke-dasharray="5 4"/>${dots}
    </svg>`;
  $('#hillEvent').textContent=event;
}
function mountHill(){
  const lab=$('.hill');
  lab.addEventListener('input',drawHill);
  $('#hillReset').onclick=()=>{
    lab.querySelectorAll('input').forEach(el=>{el.value=el.defaultValue;});
    drawHill();
  };
  drawHill();
}

function relatedMethods(code){
  const pairs=Object.entries(db.learning.related[code]||{});
  if(!pairs.length)return '';
  return '<div class="neighbors"><h2>相关方法</h2>'+pairs.map(([id,why])=>
    link(learningPath(id,viaSubject(code)),`<strong>${title(id)}</strong><span>${inline(why)}</span>`)).join('')+'</div>';
}
function algorithmFocus(g,q){
  return db.learning.guides[g.skill].find(key=>outline[key].list.includes(q));
}
function algorithmTopics(g){
  return db.learning.guides[g.skill].map(k=>{
    const via=outline[k].subjects[0];
    const trail=[esc(subjects[via]),...studyTrail(k,via).slice(0,-1).map(title)];
    return link(learningPath(k),`<small>${trail.join(' › ')}</small><strong>${title(k)}</strong>${icon('next',16)}`);
  }).join('');
}

const algorithmPath=g=>'algorithms/'+g.skill;
const algorithmLink=g=>link(algorithmPath(g),esc(g.name));
function sectionPicker(sections){
  return `<select id="algorithmSection" aria-label="跳转到学科"><option value="">跳转到学科</option>
    ${Array.from(sections,([area,rows],i)=>`<option value="${i}">${esc(area)} · ${rows.length}</option>`).join('')}</select>`;
}
function algorithmSteps(label,steps){
  if(!steps.length)return '';
  return `<h2 class="cross">${label}</h2><div class="panel algorithmPicks relatedAlgorithms">`+
    steps.map(([skill,why])=>{
      const g=db.algorithms.find(row=>row.skill===skill);
      return link(algorithmPath(g),`<div><strong>${esc(g.name)}</strong>${icon('next',16)}</div><small>${esc(why)}</small>`);
    }).join('')+'</div>';
}
function viewAlgorithms(id){
  const list=db.algorithms,selected=id&&list.find(g=>algorithmPath(g)===route);
  if(id&&!selected){
    page.innerHTML=notFound('找不到这个算法。',link('algorithms','返回算法索引'));return;
  }
  setTitle(selected?selected.name:'算法索引');
  if(selected){
    const g=selected;
    page.innerHTML=crumbs([link('algorithms','算法索引'),esc(g.name)])+
      `<h1>${esc(g.name)}</h1><p class="quiet">${g.aliases.map(esc).join(' · ')}</p>
       <div class="studyChoices">${algorithmTopics(g)}</div>
       <div class="panel algorithmPicks representatives">${g.picks.map(([q,action,aliases])=>link('q/'+q,
         `<div><strong>${esc(items[q].name)}</strong></div>
         <span>${inline(action)}</span><small>${[q,title(algorithmFocus(g,q)),...aliases.map(esc)].join(' · ')}</small>`)).join('')}</div>
       ${algorithmSteps('可以先练',g.before)}${algorithmSteps('接着练',g.after)}`;
    return;
  }
  const groups=Object.entries(db.directory);
  const skills=new Map(list.map(g=>[g.skill,g]));
  function entry(key){
    if(skills.has(key))return algorithmLink(skills.get(key));
    const t=outline[key];
    return link(learningPath(key),title(key)+(!t.list.length?'<small>待补</small>':''));
  }
  page.innerHTML=crumbs(['算法索引'])+`<h1>算法索引</h1>
    <div class="algorithmTools"><span class="quiet">按 <kbd>/</kbd> 搜索中文名、英文名或简称</span>
    ${sectionPicker(groups)}</div>`+
    groups.map(([area,keys])=>`<h2 class="cross">${esc(area)}</h2>
      <div class="algorithmIndex">${keys.map(entry).join('')}</div>`).join('');
}
function gapNote(keys,sub){
  const total=gapIds(keys).length;
  return total?`<span>·</span>${link('gaps/'+sub,'待补 '+total+' 项','class="needText"')}`:'';
}
function viewSubjects(){
  setTitle('全部学科');
  page.innerHTML=crumbs(['全部学科'])+'<h1>全部学科</h1><div class="subjectGrid">'+
    subjectOrder().map(k=>{
      const count=gapIds(bySubject[k]).length;
      return link('subject/'+k,`<strong>${esc(subjects[k])}</strong><small>${bySubject[k].length} 个专题${count?' · 待补 '+count+' 项':''}</small>`);
    }).join('')+'</div>';
}
function viewSubject(sub){
  const name=subjects[sub],keys=bySubject[sub],stats=summary(leafIds(keys));
  const stage=Object.keys(db.stageIndex).find(s=>s!=='reading'&&directStage(s)===sub);
  const focus=stage?link(coursePath(stage),'只看本阶段 '+icon('next',13),'class="resume"'):'';
  setTitle(name);
  page.innerHTML=crumbs([link('subjects','全部学科'),esc(name)])+
    `<div class="topichead"><div><h1>${esc(name)}</h1><p>${keys.length} 个专题<span>·</span>${groupSize(stats)}${gapNote(keys,sub)}</p></div>${focus}</div>`+
    branchList(keys,sub,false);
}
function branchHint(k,keep=()=>true){
  const t=outline[k];
  if(t.need)return inline(t.need);
  if(!t.children.length)return inline(t.check);
  const next=t.children.filter(keep);
  return next.slice(0,3).map(title).join(' · ')+(next.length>3?' 等':'');
}
function fork(path,label,list,hint,gaps=0,deferred=false){
  const {cores,variants}=summary(list);
  const count=cores?`${fmt(cores)} 道核心题`:deferred?'暂缓':'待补';
  const details=[];
  if(variants)details.push(fmt(variants)+' 道变式');
  if(gaps&&cores)details.push('待补 '+gaps+' 项');
  return link(path,
    `<div class="forkMain"><strong>${label}</strong><small>${hint}</small></div>
    <div class="forkStats">${count}${details.length?'<small>'+details.join(' · ')+'</small>':''}</div>${icon('arrow',16)}`,
    'class="fork'+(!cores&&gaps?' vacant':'')+'"');
}
function branchList(keys,sub,filtering=true){
  const keep=k=>!filtering||mode!=='gaps'||outline[k].gaps.length;
  const rows=keys.filter(keep).map(k=>{
    const t=outline[k];
    return fork(learningPath(k,sub),title(k),t.list,branchHint(k,keep),t.gaps.length,t.deferred);
  });
  return '<div class="forks panel">'+rows.join('')+'</div>';
}
function gapCard(code,sub){
  return `<section class="gapCard panel">
    <small>${icon('pending',17)} 待补核心题 <b>${code}</b></small>
    <h2>这道题要检验什么</h2><p>${inline(outline[code].need)}</p>
    <div class="actions">${btn('proposal',icon('download',17)+'下载本节投稿说明','secondary',`data-id="${code}"`)}
      ${link('gaps/'+sub,'查看本学科缺口 '+icon('next',15),'class="resume"')}</div>
    </section>`;
}
function viewTopic(code){
  const t=outline[code],k=t.k,n=summary(t.list),sub=viaSubject(code),root=code===k;
  setTitle(t.name);
  page.innerHTML=crumbs([...trailFor(code,sub,false),title(code)]);
  if(t.deferred){
    page.innerHTML+=`<h1>${title(code)}</h1>`+notFound('这个知识点暂缓收题。',link('subject/'+sub,'查看其他知识点'));return;
  }
  const branch=t.children.length>0;
  const algorithms=t.algorithms,archive=isArchiveIndex(code);
  const related=t.subjects.filter(id=>id!==sub).map(id=>link(learningPath(code,id),esc(subjects[id]))).join('、');
  const stats=t.list.length?`<p>${groupSize(n)}</p>`:'';
  const controls=branch&&t.list.length&&t.gaps.length?
    `<div class="toolbar treeTools"><div class="tabs">${tab('all','全部分支',null,mode)}${tab('gaps','待补',t.gaps.length,mode)}</div></div>`:'';
  const list=t.list;
  page.innerHTML+=`<div class="topichead"><div><h1>${title(code)}</h1>${stats}</div></div>
    ${archive?'<p class="nodeAlso">原编号索引。下列方法已分别列入知识树，点任一分支进入对应学科。</p>':''}
    ${t.check?`<p class="nodePrompt">${inline(t.check)}</p>`:''}
    ${related?`<p class="nodeAlso">也可从 ${related} 进入</p>`:''}
    ${controls}
    ${branch?branchList(t.children,sub):t.need?gapCard(code,sub):qList(list)}
    ${root&&k==='K1266'?hillLab():''}
    ${algorithms?.length?`<div class="algorithmLinks">${algorithms.map(algorithmLink).join('')}</div>`:''}
    ${relatedMethods(code)}`;
  if(root&&k==='K1266')mountHill();
}

// 教学缺口按节点去重，允许从多科进入。评测包按题号归到五阶段中的主学科。
let gapTerm='',gapPage=0,gapSubject='',gapData=false,gapRows=[];
const gapSize=20;
function gapPath(data,sub=''){
  return (data?'gaps/data':'gaps')+(sub?'/'+sub:'');
}
function gapTrail(id,sub,include=true){
  const path=studyTrail(id,sub);
  return [subjects[sub],...(include?path:path.slice(0,-1)).map(k=>outline[k].name)].join(' › ');
}
function viewGaps(sub='',data=false){
  setTitle(data?'待补评测数据':'待补核心题');
  const areas=subjectOrder();
  const goals=new Map(areas.map(k=>[k,gapIds(bySubject[k])]));
  const packages=new Map(areas.map(k=>[k,[]]));
  for(const q of missingPackages){
    const area=course.get(items[q].core).sub;
    packages.get(area).push(q);
  }
  const groups=data?packages:goals;
  if(!groups.has(sub))sub='';
  if(gapSubject!==sub||gapData!==data){gapPage=0;gapTerm='';}
  gapSubject=sub;gapData=data;
  const coreGaps=sub?goals.get(sub):unique([...goals.values()].flat());
  const dataGaps=sub?packages.get(sub):missingPackages;
  gapRows=data?dataGaps:coreGaps;
  const tabLink=(type,name,count)=>link(gapPath(type,sub),`${name}<span>${fmt(count)}</span>`,
    data===type?'class="chosen" aria-current="page"':'');
  const placeholder=data?'输入题号、题名或知识点':'输入方法名、别名或节点编号';
  page.innerHTML=crumbs([...(sub?[link('subject/'+sub,esc(subjects[sub]))]:[]),'待补清单'])+
    `<div class="topichead"><h1>待补清单</h1>${btn('proposal',icon('download',15)+'下载投稿说明','textbtn')}</div>
    <nav class="toolbar" aria-label="待补类型"><div class="tabs">
      ${tabLink(false,'核心题',coreGaps.length)}${tabLink(true,'评测数据',dataGaps.length)}
    </div></nav>
    <p class="nodePrompt">${data?'这里列出已有题面、题解和标程，仍缺评测包的练习。':'这里列出缺少核心题的知识点。库里已有合适的题，直接推荐题号即可。'}</p>
    <p class="note">提建议只需说明哪里有错、缺了什么。投稿时可把想法或原稿和这份说明交给 AI 整理。</p>
    <div class="gapSearch"><select id="gapArea" aria-label="选择学科"><option value="">全部学科</option>
    ${areas.filter(k=>groups.get(k).length||k===sub).map(k=>`<option value="${k}" ${sub===k?'selected':''}>${esc(subjects[k])}（${groups.get(k).length}）</option>`).join('')}</select>
    <input type="search" id="gapFilter" aria-label="${placeholder}" placeholder="${placeholder}" autocomplete="off" value="${esc(gapTerm)}"></div>
    <p class="quiet" id="gapCount" aria-live="polite"></p><div id="gapList"></div>`;
  renderGaps();
}
function dataGapRow(q){
  const t=items[q],{s,sub,leaf}=course.get(t.core);
  return link('q/'+q,
    `<small>第 ${s} 阶段 · ${inline(gapTrail(leaf,sub))}</small>
    <div><strong>${esc(t.name)}</strong><b>${q}</b><small>修订 ${t.v} · ${isCore(q)?'核心题':'变式'}</small></div>${icon('arrow',16)}`,
    'class="gapResult"');
}
function renderGaps(){
  const term=normal(gapTerm),matches=queryMatcher(gapTerm);
  const rows=!term?gapRows:gapRows.filter(code=>{
    if(gapData){
      const t=items[code],{s,sub,leaf}=course.get(t.core);
      return matches(normal([code,t.name,stages[s],...studyTrail(leaf,sub),...studyTerms(leaf,sub)].join('|')));
    }
    const t=outline[code];
    return (gapSubject?[gapSubject]:t.subjects).some(area=>
      matches(normal([area,...studyTrail(code,area),...studyTerms(code,area),t.check,t.need].join('|'))));
  });
  const pages=Math.ceil(rows.length/gapSize);
  gapPage=Math.max(0,Math.min(pages-1,gapPage));
  $('#gapCount').textContent=gapData?`共 ${fmt(rows.length)} 道 · 按主学科列出五个阶段的练习`:
    `共 ${rows.length} 项 · 跨学科目标只计一次`;
  const reset=term?btn('clearGaps','清空搜索','secondary'):link(gapPath(gapData),'查看全部学科','class="inlineLink"');
  const empty=term?'没有找到符合条件的待补目标':
    `${esc(subjects[gapSubject]||'全库')}暂时没有待补的${gapData?'评测包':'核心题'}。`;
  $('#gapList').innerHTML=(rows.length?'<div class="panel">'+rows.slice(gapPage*gapSize,(gapPage+1)*gapSize).map(code=>{
    if(gapData)return dataGapRow(code);
    const t=outline[code],sub=gapSubject||t.subjects[0];
    return link(learningPath(code,sub),
      `<small>${inline(gapTrail(code,sub,false))}</small><div><strong>${title(code)}</strong><b>${code}</b></div><p>${inline(t.need)}</p>${icon('arrow',16)}`,
      'class="gapResult"');
  }).join('')+'</div>':notFound(empty,reset))+
    (pages>1?`<div class="pager">${btn('lessGaps','上一页','secondary',gapPage?'':'disabled')}<span>第 ${gapPage+1} / ${pages} 页</span>${btn('moreGaps','下一页','secondary',gapPage+1===pages?'disabled':'')}</div>`:'');
}
function proposal(code){
  if(!code){download('CONTRIBUTING.md',db.contributing);return;}
  const t=outline[code];
  if(!t?.need)return;
  const paths=t.subjects.map(s=>'- '+gapTrail(code,s)).join('\n');
  download(code+'-投稿提案.md',`${db.contributing}
## 本次待补目标 · ${t.name}

${paths}

- 节点编号　${code}
- 题库快照　${db.snapshot}
- 学生要独立回答的问题　${t.check}
- 待补的判断　${t.need}
`);
}
// 只处理仓库使用的 Markdown 子集。普通正文、代码和公式各自处理。
function math(tex,displayMode){
  const render=source=>katex.renderToString(source,{displayMode,trust:false,strict:'ignore',maxExpand:500,maxSize:80});
  // 并列的独立等式可在逗号后换行，保留单个等式内的排版。
  if(displayMode&&tex.includes('\\qquad')&&!/\\(begin|left|right)|&|\n/.test(tex)){
    const parts=tex.split(/(?<=,)\s*\\qquad\s+/);
    if(parts.length>1&&parts.every(s=>s.includes('='))){
      try{return '<div class="equations">'+parts.map(render).join('')+'</div>';}
      catch{/* 跨分隔符的命令仍按原式排版。 */}
    }
  }
  try{return render(tex);}
  catch{return `<code class="tex">${esc(tex)}</code>`;}
}
function inline(text){
  const parts=text.split(/(`[^`\n]+`|\$[^$\n]+\$|\*\*.+?\*\*)/g);
  return parts.map((s,i)=>!(i%2)?esc(s):s[0]==='$'?math(s.slice(1,-1),false):
    s[0]==='`'?'<code>'+esc(s.slice(1,-1))+'</code>':'<b>'+inline(s.slice(2,-2))+'</b>').join('');
}
function block(text,language=''){
  return `<div class="sample">${btn('copy',icon('copy',15),'icon','aria-label="复制内容" title="复制"')}<pre><code class="${language}">${esc(text)}</code></pre></div>`;
}
// 题面和题解使用带首尾竖线的表格。行内代码和公式里的竖线不分列。
function tableRow(line){
  if(!line?.startsWith('|')||!line.trimEnd().endsWith('|'))return [];
  const cells=[];
  let start=1,cell='';
  for(const m of line.slice(1).matchAll(/`[^`\n]+`|\$[^$\n]+\$|\\\||\|/g)){
    const end=m.index+1;
    cell+=line.slice(start,end);
    if(m[0]==='|'){cells.push(cell.trim());cell='';}
    else cell+=m[0]==='\\|'?'|':m[0];
    start=end+m[0].length;
  }
  return cell?[]:cells;
}
function markdown(text){
  const lines=text.split('\n');
  let html='',group='';
  function close(){if(group){html+='</'+group+'>';group='';}}
  for(let i=0;i<lines.length;i++){
    const line=lines[i];
    const m=line.match(/^(\d+\.|[-*])\s+(.*)/);
    if(m){
      const node=m[1].endsWith('.')?'ol':'ul';
      if(group!==node){close();group=node;html+='<'+group+'>';}
      html+='<li>'+inline(m[2])+'</li>';continue;
    }
    close();
    if(!line.trim()||line.startsWith('# '))continue;
    if(line.startsWith('|')&&lines[i+1]?.startsWith('|')){
      const headers=tableRow(line),rules=tableRow(lines[i+1]);
      if(headers.length&&headers.length===rules.length&&rules.every(s=>/^:?-{3,}:?$/.test(s))){
        html+='<div class="proseTable"><table><thead><tr>'+headers.map(s=>'<th scope="col">'+inline(s)+'</th>').join('')+'</tr></thead><tbody>';
        i++;
        while(i+1<lines.length){
          const cells=tableRow(lines[i+1]);
          if(cells.length!==headers.length)break;
          html+='<tr>'+cells.map(s=>'<td>'+inline(s)+'</td>').join('')+'</tr>';
          i++;
        }
        html+='</tbody></table></div>';
        continue;
      }
    }
    if(line.startsWith('```')||line.trim()==='$$'){
      const fence=line.startsWith('```')?'```':'$$',buf=[];
      while(++i<lines.length&&lines[i].trim()!==fence)buf.push(lines[i]);
      html+=fence==='$$'?math(buf.join('\n'),true):block(buf.join('\n'));
    }else if(line.startsWith('## '))html+='<h2>'+inline(line.slice(3))+'</h2>';
    else if(line.startsWith('### '))html+='<h3>'+inline(line.slice(4))+'</h3>';
    else html+='<p>'+inline(line)+'</p>';
  }
  close();return html;
}
let readerTab='statement',readerFiles;
function viewQuestion(q){
  const it=items[q],k=it.k,partners=families[family(q)].filter(x=>x!==q);
  const sourcePath=questionPath(q),node=learningKey(sourcePath);
  const names=['题面','题解','标程'],current=['statement','solution','code'].indexOf(readerTab);
  const source=readerFiles[current];
  setTitle(it.name);
  const related=partners.sort((a,b)=>Number(isCore(b))-Number(isCore(a))).map(x=>
    `<div class="associate">${tag(x)}<div>${nameLink(x)}${items[x].k===k?'':topicLink(studyRoot(x))}</div></div>`).join('');
  const {s,sub,leaf}=course.get(it.core);
  const fromStage=!!backAfter&&backAfter===coursePath(s,sub,leaf);
  const fromAlgorithm=backAfter?.startsWith('algorithms/');
  const fromGaps=isPath(backAfter,'gaps/data')&&!it.download&&!it.hasAssessment&&s!=='reading';
  const back=fromStage||fromAlgorithm||fromGaps?backAfter:inReading(node)?'prelim':sourcePath;
  const trail=fromStage?stageTrail(s,sub,leaf):inReading(node)?[link('prelim','初赛基础')]:trailFor(node,viaSubject(node,sourcePath));
  page.innerHTML=crumbs([...trail,q])+
    `<div class="reader"><div class="headline"><h1>${esc(it.name)}</h1>${tag(q)}</div>
    <div class="toolbar">
      <div class="tabs">${['statement','solution','code'].map((x,i)=>tab(x,names[i],null,readerTab)).join('')}</div>
      ${btn('download',icon('download',15)+'保存'+names[current],'textbtn')}</div>
    <article>${current===2?block(source,'cpp'):markdown(source)}</article>
    ${alsoStudy(q)}
    ${related?'<h2>同组练习</h2>'+related:''}
    <details><summary>${it.prior?'同一任务的另一种思路':isCore(q)?'解题关键':'与核心题的联系'}</summary><p>${inline(readerFiles[3])}</p></details>
    <div class="return">${link(back,icon('back',16)+'返回'+(fromGaps?'待补清单':fromAlgorithm?'算法专题':back==='prelim'?'初赛基础':'题组'))}</div></div>`;
}
function showModal(name,body,cls=''){
  popup.className=cls;
  popup.innerHTML=`<div class="modalhead"><h2 id="modal-title">${name}</h2>${btn('close',icon('close'),'icon','aria-label="关闭"')}</div>`+body;
  popup.showModal();
}
const normal=s=>s.normalize('NFKC').toLowerCase().replace(/[\s‐‑–—_-]/g,'');
// 连写可以输入完整路径。空格分词时也允许省掉中间的层次。
function queryMatcher(value){
  const term=normal(value),parts=unique(value.split(/[\s›>]+/).map(normal).filter(Boolean));
  return key=>key.includes(term)||(parts.length>1&&parts.every(word=>key.includes(word)));
}
let searchData=[];
function searchResults(value){
  const term=normal(value),matches=queryMatcher(value),dst=$('#results');
  if(!indexReady){dst.textContent='正在读取题库目录…';return;}
  const sorted=term?searchData.filter(x=>matches(x.key)).map(x=>[x,score(x)])
    .sort((a,b)=>b[1]-a[1]).map(row=>row[0]):[];
  function score(x){
    const exact=normal(x.id)===term||normal(x.name)===term;
    const alias=x.aliases?.some(v=>normal(v)===term);
    const old=x.former?.some(v=>normal(v)===term);
    // 教学分支和归档章有时共用别名。匹配程度相同时先给出算法索引里的完整入口。
    return (exact?10:alias?8:old?6:normal(x.name).startsWith(term)?4:0)
      +(x.skill&&(exact||alias)?3:x.knowledge?2:0)+(x.directory?0.5:0);
  }
  function hint(x){
    if(x.former?.some(v=>normal(v)===term))return x.id+' · 旧称 · '+x.hint;
    const match=x.picks?.find(name=>normal(name).includes(term));
    return match?x.id+' · '+match+' 首练':x.hint;
  }
  dst.innerHTML=term?(sorted.slice(0,80).map(x=>link(x.path,`${icon(x.type,17)}<span>${inline(x.name)}</span><small>${inline(hint(x))}</small>`)).join('')||
    '<p class="quiet">没有匹配的题目或知识点。</p>')+(sorted.length>80?'<p class="quiet">显示前 80 条，请输入更具体的词。</p>':''):
    '<p class="quiet">也可按题号查找，如 Q000001。</p>';
  dst.scrollTop=0;
}
function showSearch(){
  showModal('搜索题库','<input id="query" type="search" autocomplete="off" aria-label="搜索知识点、方法、题目或题号" placeholder="输入知识点、方法、题目或题号"><div id="results"></div>','searchBox');
  const query=$('#query');
  query.focus();searchResults('');
  if(!indexReady)ensureCatalog().then(()=>{
    if(query.isConnected)searchResults(query.value);
  }).catch(()=>{if(query.isConnected)$('#results').textContent='目录读取失败，请关闭后重试。';});
}
function download(name,body){
  const url=URL.createObjectURL(new Blob([body],{type:'text/plain;charset=utf-8'}));
  const a=document.createElement('a');a.href=url;a.download=name;a.click();
  setTimeout(()=>URL.revokeObjectURL(url),5000);
}
async function copyCode(b){
  const pre=b.nextElementSibling;
  try{
    await navigator.clipboard.writeText(pre.textContent);toast('已复制');
  }catch{
    const range=document.createRange();range.selectNodeContents(pre);
    const s=getSelection();s.removeAllRanges();s.addRange(range);
    toast(document.execCommand('copy')?'已复制':'已选中内容，请手动复制');
  }
}
function menu(on){
  const toggle=$('[data-act="menu"].mobile');
  toggle.setAttribute('aria-expanded',String(on));
  toggle.setAttribute('aria-label',on?'关闭目录':'打开目录');
  document.body.classList.toggle('menuShow',on);
  $('#shade').hidden=!on;
  page.inert=on;
  toc.inert=on;
  if(on)revealSelection();
}
function go(path){if(location.hash==='#/'+path)router();else location.hash='/'+path;}
// 旧版书签引向现有的查询入口。
const redirects={
  'ready':'data','algorithms/routes':'stages',
  'group/G0501':'topic/K1006','group/G0502':'topic/K1007',
  'group/G0505':'topic/K1015','group/G0508':'topic/K1017'
};
function isStage(s,sub,key){
  if(!Object.hasOwn(stages,s)||!Object.hasOwn(db.stageIndex,s))return false;
  if(!sub)return !key;
  if(!Object.hasOwn(db.stageIndex[s],sub))return false;
  return !key||groupInStage(s,sub,key).length>0;
}
// 阶段调整后，旧书签仍可按原编号打开这个知识点的全部练习。
function stageBookmark(path){
  const match=/^stage\/(\d+)\/(K\d{4})(?:\/([KGNT][\d-]+))?$/.exec(path);
  if(!match)return path;
  const [,s,sub,key]=match;
  if(!Object.hasOwn(stages,s)||!Object.hasOwn(bySubject,sub)||isStage(s,sub,key))return path;
  if(!key)return 'subject/'+sub;
  return Object.hasOwn(outline,key)?learningPath(key,sub):path;
}
function renderList(){
  if(topicKey)viewTopic(topicKey);
  else if(route.startsWith('stage/'))viewStage(...route.split('/').slice(1));
}
function reportError(e){
  console.error(e);
  const message=hosted?(location.protocol==='file:'?'站点版需要通过 HTTP 打开。双击使用请打开单文件离线版。':
    '未能读取题库文件。请检查网络连接，或刷新页面获取新版本。'):
    '无法读取离线题库。请使用支持 gzip 解压的新版浏览器，或检查文件是否完整。';
  page.innerHTML=notFound(message,btn('retryLoad','重新加载','secondary'));
}
async function router(){
  const current=++token;
  if(!indexReady){
    if(hosted){menu(false);page.innerHTML='<p class="loading">正在读取题库目录…</p>';}
    try{await ensureCatalog();}
    catch(e){if(current===token)reportError(e);return;}
    if(current!==token)return;
  }
  const previous=route;
  if(previous!==undefined)scrolls.set(previous,window.scrollY);
  route=location.hash.replace(/^#\/?/,'');
  if(previous!==route)$('#toast').hidden=true;
  if(Object.hasOwn(redirects,route))route=redirects[route];
  if(route.startsWith('stage/'))route=stageBookmark(route);
  if(/^(?:ready|algorithms\/routes)\/R[0-9]+$/.test(route))route='stages';
  const [kind,id,sub,key]=route.split('/');
  topicKey=null;question=null;
  menu(false);
  if(popup.open)popup.close();
  topicKey=learningKey(route)||null;
  if(kind==='q'&&Object.hasOwn(items,id)){
    if(learningKey(previous)||previous?.startsWith('stage/')||isPath(previous,'gaps/data')||db.algorithms.some(g=>algorithmPath(g)===previous))backAfter=previous;
    else if(!previous?.startsWith('q/'))backAfter='';
    topicKey=items[id].k;question=id;
  }
  reveal(question?questionPath(question):route);
  nav();
  if(!question&&!previous?.startsWith('q/')){
    mode='all';
    expanded.clear();
  }
  if(!route){tree.scrollTop=0;homeTable(delivery.home);}
  else if(kind==='prelim'||(kind==='subject'&&id===db.learning.reading)||(!question&&topicKey&&inReading(topicKey)))viewPrelim();
  else if(kind==='stages')viewStages();
  else if(kind==='stage'&&isStage(id,sub,key))viewStage(id,sub,key);
  else if(kind==='gaps'&&id==='data'&&(!sub||Object.hasOwn(bySubject,sub)))viewGaps(sub,true);
  else if(kind==='gaps'&&(!id||Object.hasOwn(bySubject,id)))viewGaps(id);
  else if(kind==='license'&&selfTest)viewLicense();
  else if(kind==='data')viewData(id);
  else if(kind==='subjects')viewSubjects();
  else if(kind==='subject'&&Object.hasOwn(bySubject,id))viewSubject(id);
  else if(kind==='algorithms')viewAlgorithms(id);
  else if(question){
    readerTab='statement';readerFiles=null;
    page.innerHTML='<p class="loading">正在读取题面…</p>';
    try{
      const content=hosted?await hostedFiles(id):(await chapter(topicKey))[id];
      if(current!==token)return;
      readerFiles=content;
    }catch(e){
      if(current===token)reportError(e);return;
    }
    viewQuestion(id);
  }else if(topicKey)viewTopic(topicKey);
  else{setTitle('没有找到');page.innerHTML=notFound('找不到这个题号或知识点。',link('','返回总览'));}
  const restoreScroll=!question&&(previous?.startsWith('q/')||kind==='gaps'&&!!learningKey(previous))&&scrolls.has(route);
  window.scrollTo(0,restoreScroll?scrolls.get(route):0);
}
function navigate(){router().catch(reportError);}
async function actions(e){
  if(e.target.closest('[data-act="skip"]')){e.preventDefault();page.focus();return;}
  const a=e.target.closest('a');
  if(a){
    if(popup.open)popup.close();
    menu(false);
    if(a.href===location.href){e.preventDefault();navigate();}
    return;
  }
  if(e.target===popup){
    const r=popup.getBoundingClientRect();
    if(e.clientX<r.left||e.clientX>r.right||e.clientY<r.top||e.clientY>r.bottom)popup.close();
  }
  const b=e.target.closest('[data-act]');
  if(!b)return;
  const {act,q,id,value}=b.dataset;
  if(act==='retryLoad'){navigate();return;}
  if(act==='expand'&&!indexReady){
    b.setAttribute('aria-busy','true');
    try{await ensureCatalog();}
    catch{toast('读取目录失败，请重试');return;}
    finally{b.removeAttribute('aria-busy');}
  }
  switch(act){
    case 'jump':jumpTo(sections[Number(b.dataset.pos)]);break;
    case 'filename':{
      const name=q+'-data.zip';
      try{await navigator.clipboard.writeText(name);toast('已复制 '+name);}
      catch{toast('文件名　'+name);}
      break;
    }
    case 'menu':menu(!document.body.classList.contains('menuShow'));break;
    case 'close':popup.close();break;
    case 'expand':{
      const y=tree.scrollTop;
      opened.has(id)?opened.delete(id):opened.add(id);
      nav();
      tree.scrollTop=y;
      tree.querySelector(`button[data-id="${id}"]`)?.focus({preventScroll:true});
      break;
    }
    case 'fold':opened.clear();nav();break;
    case 'license':{
      const file=Object.entries(db.licenses||{})[Number(id)];
      if(file)download(...file);
      break;
    }
    case 'proposal':proposal(id);break;
    case 'lessGaps':case 'moreGaps':
      gapPage+=act==='moreGaps'?1:-1;renderGaps();window.scrollTo(0,0);break;
    case 'clearGaps':
      gapTerm='';gapPage=0;$('#gapFilter').value='';renderGaps();$('#gapFilter').focus();break;
    case 'search':showSearch();break;
    case 'help':
      showModal('使用说明',`<h3>按阶段学习</h3>
        <p>${link('stages','学习阶段','class="inlineLink"')}按先修知识安排。每组只放在一个阶段，展开核心题旁的变式可以查看同组题目。</p>
        <h3>按方法查题</h3><p>按 <kbd>/</kbd> 搜题号、题名或算法别名。知识树保留跨学科入口，重复出现的题号指向同一题。</p>
        <h3>阅读与下载</h3><p>每题可分别保存题面、题解和 C++ 标程。初赛常识集中在${link('prelim','《初赛基础》','class="inlineLink"')}。${selfTest?'本版未附评测包。'+link('license','许可与署名','class="inlineLink"'):link('data','数据包','class="inlineLink"')+'按题号另查。'}</p>
        <h3>建议与投稿</h3><p>直接说明位置和问题即可。${link('gaps','待补清单','class="inlineLink"')}按学科列出缺少的核心题和评测数据，也可以在这里下载给 AI 的投稿说明。</p>`);
      break;
    case 'tab':
      if(question){readerTab=value;viewQuestion(question);}
      else{mode=value;viewTopic(topicKey);}
      page.querySelector('button[data-value="'+value+'"]')?.focus({preventScroll:true});
      break;
    case 'variants':
      expanded.has(q)?expanded.delete(q):expanded.add(q);
      renderList();
      page.querySelector('button[data-q="'+q+'"]')?.focus({preventScroll:true});
      break;
    case 'copy':await copyCode(b);break;
    case 'download':{
      const i=['statement','solution','code'].indexOf(readerTab);
      download(question+'-'+['题面.md','题解.md','std.cpp'][i],i===1?readerFiles[1]+'\n\n## 参考代码\n\n```cpp\n'+readerFiles[2]+'```\n':readerFiles[i]);break;
    }
  }
}
async function change(e){
  const el=e.target;
  if(el.id==='gapArea'){go(gapPath(gapData,el.value));return;}
  if(el.id==='algorithmSection'&&el.value!==''){
    const heading=page.querySelectorAll('h2.cross')[Number(el.value)];
    el.value='';
    jumpTo(heading);
    return;
  }
}
function keyboard(e){
  if(e.key==='Escape'&&popup.open){
    e.preventDefault();popup.close();return;
  }
  if(e.key==='Escape'&&document.body.classList.contains('menuShow')){
    menu(false);
    $('.mobile[data-act="menu"]').focus();
  }
  if(e.ctrlKey||e.altKey||e.metaKey)return;
  if(!popup.open&&e.target.matches('input,select,textarea,[contenteditable]'))return;
  if(!popup.open&&e.key==='/'){e.preventDefault();showSearch();return;}
  if(!popup.open||!$('#query'))return;
  const active=document.activeElement;
  if(e.key==='Enter'&&active===$('#query'))$('#results a')?.click();
  if(['ArrowUp','ArrowDown'].includes(e.key)){
    e.preventDefault();
    const a=[$('#query'),...document.querySelectorAll('#results a')];
    a[(a.indexOf(active)+(e.key==='ArrowUp'?-1:1)+a.length)%a.length].focus();
  }
}
async function loadCatalog(){
  if(hosted){
    const [index]=await Promise.all([readAsset('catalog',delivery.catalog),mathLibrary()]);
    if(index.snapshot!==delivery.snapshot)throw new Error('目录快照不同');
    db=index;
  }else db=await unpack($('#metadata').textContent);
  ({items,topics,subjects,stages}=db);
  chapters=JSON.parse($('#chapters').textContent);
  ids=Object.keys(items);
  const starterNames=new Map();
  for(const g of db.algorithms){
    const terms=[g.name,...g.aliases];
    searchData.push({id:g.skill,name:g.name,path:algorithmPath(g),hint:'算法专题 · '+g.picks.length+' 题',
      key:normal([g.skill,...terms,...g.picks.flatMap(r=>r[2])].join('|')),aliases:g.aliases,skill:true,type:'open'});
    for(const [q,,aliases] of g.picks){
      if(!starterNames.has(q))starterNames.set(q,new Set());
      for(const word of [...terms,...aliases])starterNames.get(q).add(word);
    }
  }
  for(const q of ids){
    (siblings[items[q].core]??=[]).push(q);
    (families[family(q)]??=[]).push(q);
  }
  catalogue();
  buildStages();
  searchData.push({id:'gaps/data',name:'待补评测数据',path:'gaps/data',hint:fmt(missingPackages.length)+' 道练习',
    type:'pending',key:'待补评测数据|缺数据|缺评测包',knowledge:true});
  const reading=db.learning.reading;
  const keywords=Object.entries(outline).filter(([,v])=>v.subjects[0]===reading).map(([id,v])=>[id,v.name,...v.aliases].join('|'));
  const aliases=[subjects[reading],...(db.subjectAliases[reading]||[]),...db.learning.subjects[reading].map(k=>outline[k].name)];
  searchData.push({id:reading,name:'初赛基础',path:'prelim',type:'book',knowledge:true,
    hint:'计算机基础、流程图与竞赛规则',aliases,key:normal([reading,'初赛基础',...aliases,...keywords].join('|'))});
  for(const [id,name] of Object.entries(stages))searchData.push({id:'stage/'+id,name,path:'stage/'+id,type:'open',knowledge:true,
    hint:'学习阶段',key:normal(name)});
  topSubjects();
  for(const q of ids){
    const names=Array.from(starterNames.get(q)||[]);
    searchData.push({id:q,name:items[q].name,path:'q/'+q,
      hint:q+' · '+outline[studyRoot(q)].name,picks:names,
      key:normal([items[q].name,q,...names].join('|')),type:'book'});
  }
}
async function init(){
  document.addEventListener('click',actions);
  document.addEventListener('change',change);
  document.addEventListener('keydown',keyboard);
  document.addEventListener('input',e=>{
    if(e.target.id==='dataQuery')dataSearch();
    if(e.target.id==='query')searchResults(e.target.value);
    if(e.target.id==='gapFilter'){gapTerm=e.target.value;gapPage=0;renderGaps();}
  });
  new MutationObserver(refreshContents).observe(page,{childList:true});
  window.addEventListener('scroll',trackSection,{passive:true});
  window.addEventListener('resize',()=>{
    if(window.innerWidth>960&&document.body.classList.contains('menuShow'))menu(false);
    trackSection();
  });
  window.addEventListener('hashchange',navigate);
  history.scrollRestoration='manual';
  if(firstVisit())previewHome();
  else await router();
}
init().catch(reportError);
