#pragma once
// 遥控网页：原样烧在 Flash 里，浏览器访问根路径时整页发出去
const char INDEX_HTML[] PROGMEM = R"HTMLDOC(
<!DOCTYPE html>
<html lang="zh-CN">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1, user-scalable=no">
<title>舵机云台遥控 · ESP8266</title>
<style>
  :root{
    --bg:#1d1f24; --panel:#2a2d35; --panel2:#343843; --line:#4a4f5c;
    --txt:#e8e9ec; --sub:#9aa0ad; --acc:#ff9a1f; --acc2:#ffb95c; --ok:#5fd38a; --err:#ff6b6b;
  }
  *{box-sizing:border-box; -webkit-tap-highlight-color:transparent}
  html,body{margin:0; height:100%; background:var(--bg); color:var(--txt);
    font-family:"Segoe UI","Microsoft YaHei","PingFang SC","Noto Sans SC",sans-serif; user-select:none}
  .wrap{max-width:920px; margin:0 auto; padding:14px}
  header{display:flex; align-items:center; justify-content:space-between; gap:10px; margin-bottom:12px}
  h1{font-size:18px; margin:0; letter-spacing:.5px}
  h1 small{display:block; font-size:11px; color:var(--sub); font-weight:normal; margin-top:2px}
  .led{display:flex; align-items:center; gap:6px; font-size:12px; color:var(--sub); background:var(--panel);
    border:1px solid var(--line); border-radius:999px; padding:5px 10px}
  .dot{width:9px; height:9px; border-radius:50%; background:#777; box-shadow:0 0 0 2px rgba(255,255,255,.05) inset}
  .dot.ok{background:var(--ok)} .dot.err{background:var(--err)}

  .grid{display:grid; grid-template-columns:1fr 1fr; gap:12px}
  @media (max-width:720px){ .grid{grid-template-columns:1fr} }
  .card{background:var(--panel); border:1px solid var(--line); border-radius:14px; padding:14px;
    box-shadow:0 6px 18px rgba(0,0,0,.35), 0 1px 0 rgba(255,255,255,.04) inset}
  .card h2{margin:0 0 10px; font-size:13px; color:var(--sub); font-weight:600; letter-spacing:1px; text-transform:uppercase}

  /* 摇杆 */
  .joy-wrap{display:flex; justify-content:center; padding:4px 0}
  .joy{position:relative; width:260px; height:260px; border-radius:50%;
    background:radial-gradient(circle at 50% 35%, #3d424d, #22252b 70%);
    border:2px solid #555b68; box-shadow:0 10px 24px rgba(0,0,0,.5), 0 1px 0 rgba(255,255,255,.08) inset; touch-action:none}
  .joy::before{content:""; position:absolute; left:50%; top:50%; width:2px; height:100%; background:rgba(255,255,255,.07); transform:translateX(-50%)}
  .joy::after{content:""; position:absolute; left:50%; top:50%; height:2px; width:100%; background:rgba(255,255,255,.07); transform:translateY(-50%)}
  .knob{position:absolute; left:50%; top:50%; width:78px; height:78px; margin:-39px 0 0 -39px; border-radius:50%;
    background:radial-gradient(circle at 35% 30%, #ffc46b, var(--acc) 55%, #c96f00);
    box-shadow:0 6px 14px rgba(0,0,0,.55), 0 2px 0 rgba(255,255,255,.35) inset; cursor:grab; transition:transform .05s}
  .knob:active{cursor:grabbing}
  .hint{font-size:11px; color:var(--sub); text-align:center; margin-top:8px}

  /* 读数 */
  .axes{display:flex; gap:10px; margin-bottom:12px}
  .axis{flex:1; background:var(--panel2); border:1px solid var(--line); border-radius:10px; padding:10px}
  .axis .k{font-size:11px; color:var(--sub)}
  .axis .v{font-size:30px; font-weight:700; font-variant-numeric:tabular-nums; line-height:1.1}
  .axis .v em{font-style:normal; font-size:13px; color:var(--sub); font-weight:400; margin-left:2px}
  .axis.x .v{color:var(--acc2)} .axis.y .v{color:#7cc7ff}
  .bar{height:6px; border-radius:3px; background:#1a1c21; margin-top:8px; overflow:hidden; position:relative}
  .bar i{position:absolute; left:0; top:0; height:100%; width:50%; background:var(--acc); border-radius:3px; transition:width .08s}
  .axis.y .bar i{background:#7cc7ff}

  /* 按钮 */
  .pad{display:grid; grid-template-columns:repeat(3,64px); grid-template-rows:repeat(3,64px); gap:8px; justify-content:center; margin-top:4px}
  .pbtn{border:1px solid var(--line); background:linear-gradient(#3a3f4a,#2a2d35); color:var(--txt); border-radius:12px;
    font-size:22px; cursor:pointer; box-shadow:0 2px 0 rgba(0,0,0,.4); touch-action:none}
  .pbtn:active{transform:translateY(1px); background:linear-gradient(#2a2d35,#3a3f4a)}
  .pbtn.center{background:linear-gradient(#ff9a1f,#d97a00); color:#1b1b1b; font-weight:700; font-size:13px; border-color:#e58a1a}
  .row{display:flex; gap:8px; flex-wrap:wrap; margin-top:12px}
  .btn{flex:1; min-width:96px; border:1px solid var(--line); background:var(--panel2); color:var(--txt);
    padding:10px 8px; border-radius:10px; font-size:13px; cursor:pointer}
  .btn:active{background:#3f4450}
  .btn.pri{background:linear-gradient(#ff9a1f,#d97a00); color:#1b1b1b; font-weight:700; border-color:#e58a1a}
  .step{display:flex; align-items:center; gap:6px; margin-top:10px; font-size:12px; color:var(--sub)}
  .step button{width:36px; height:30px; border-radius:8px; border:1px solid var(--line); background:var(--panel2); color:var(--txt); cursor:pointer}
  .step button.on{background:var(--acc); color:#1b1b1b; border-color:#e58a1a; font-weight:700}

  /* 设置 */
  label{display:block; font-size:12px; color:var(--sub); margin:8px 0 4px}
  input[type=text]{width:100%; padding:9px 10px; border-radius:9px; border:1px solid var(--line); background:#1a1c21; color:var(--txt); font-size:14px}
  input[type=range]{width:100%}
  .toggle{display:flex; align-items:center; gap:8px; margin-top:10px; font-size:13px}
  .sw{position:relative; width:44px; height:24px; border-radius:12px; background:#1a1c21; border:1px solid var(--line); cursor:pointer}
  .sw i{position:absolute; top:2px; left:2px; width:18px; height:18px; border-radius:50%; background:#777; transition:left .15s}
  .sw.on{background:rgba(95,211,138,.25); border-color:var(--ok)} .sw.on i{left:22px; background:var(--ok)}
  .log{margin-top:10px; max-height:110px; overflow:auto; font-size:11px; line-height:1.6; color:var(--sub); background:#1a1c21; border:1px solid var(--line); border-radius:9px; padding:8px}
  .log b{color:var(--txt); font-weight:600}
  .note{font-size:11px; color:var(--sub); line-height:1.6; margin-top:8px}
  code{background:#1a1c21; padding:1px 5px; border-radius:4px; color:var(--acc2)}
</style>
</head>
<body>
<div class="wrap">
  <header>
    <h1>舵机云台遥控 <small>ESP8266 · GPIO4 = x 左右 · GPIO5 = y 上下 · 开机都是 90°</small></h1>
    <div class="led"><span class="dot" id="led"></span><span id="ledTxt">未连接</span></div>
  </header>

  <div class="grid">
    <!-- ===== 视图：摇杆 ===== -->
    <div class="card">
      <h2>摇杆（拖动或键盘 ↑↓←→，空格回中）</h2>
      <div class="joy-wrap"><div class="joy" id="joy"><div class="knob" id="knob"></div></div></div>
      <div class="hint">松手摇杆自动回中；舵机会保持最后位置</div>

      <div class="axes" style="margin-top:14px">
        <div class="axis x"><div class="k">X 轴 · 左右 · GPIO4</div><div class="v"><span id="vx">90</span><em>°</em></div><div class="bar"><i id="bx"></i></div></div>
        <div class="axis y"><div class="k">Y 轴 · 上下 · GPIO5</div><div class="v"><span id="vy">90</span><em>°</em></div><div class="bar"><i id="by"></i></div></div>
      </div>

      <div class="pad">
        <div></div><button class="pbtn" data-d="y-">▲</button><div></div>
        <button class="pbtn" data-d="x-">◀</button><button class="pbtn center" id="btnCenter">回中<br>90/90</button><button class="pbtn" data-d="x+">▶</button>
        <div></div><button class="pbtn" data-d="y+">▼</button><div></div>
      </div>
      <div class="step">每次按一下走 <span id="steps"></span> 度（点数字切换）</div>
    </div>

    <!-- ===== 视图：设置 ===== -->
    <div class="card">
      <h2>连接</h2>
      <label>发送地址模板（{x} {y} 会换成角度，留空用默认）</label>
      <input type="text" id="tpl" value="/servo?x={x}&amp;y={y}">
      <div class="note" id="hostNote">当前地址：读取中…</div>
      <div class="toggle"><div class="sw" id="swTest"><i></i></div><span id="swTestTxt">测试模式：关（真发到 ESP8266）</span></div>

      <label>摇杆最大速度：<span id="spdV">400</span> 度/秒</label>
      <input type="range" id="spd" min="5" max="600" value="400">
      <div class="note">固件直通不限速，这个值只控制网页每秒送多少度</div>

      <div class="row">
        <button class="btn" data-set="90">X=90</button>
        <button class="btn" data-sety="90">Y=90</button>
        <button class="btn" data-set="0">X=0</button>
        <button class="btn" data-set="180">X=180</button>
        <button class="btn" data-sety="0">Y=0</button>
        <button class="btn" data-sety="180">Y=180</button>
      </div>
      <div class="row"><button class="btn pri" id="btnSendNow">立即发送当前角度</button></div>

      <div class="log" id="log"></div>
      <div class="note">ESP8266 那边要能接收 <code>GET /servo?x=角度&amp;y=角度</code>（0～180）。地址不一样就改上面的模板。</div>
    </div>
  </div>
</div>

<script>
(function(){
  // ===== 状态 =====
  const S = { x:90, y:90, step:5, test:false, tpl:'/servo?x={x}&y={y}', spd:400, joyX:0, joyY:0, lastSent:'' };

  const $ = id => document.getElementById(id);
  const joy=$('joy'), knob=$('knob'), led=$('led'), ledTxt=$('ledTxt'), log=$('log');
  const clamp=(v,a,b)=>Math.max(a,Math.min(b,v));

  function render(){
    $('vx').textContent=S.x; $('vy').textContent=S.y;
    $('bx').style.width=(S.x/180*100)+'%'; $('by').style.width=(S.y/180*100)+'%';
    const r=joy.getBoundingClientRect(), rad=r.width/2-48;
    knob.style.transform=`translate(${S.joyX*rad}px, ${S.joyY*rad}px)`;
  }
  function addLog(s, ok){
    const d=document.createElement('div');
    d.innerHTML='<b>'+new Date().toLocaleTimeString()+'</b> '+s;
    if(ok===false) d.style.color='var(--err)';
    log.prepend(d); while(log.children.length>40) log.lastChild.remove();
  }
  function setLed(state, txt){ led.className='dot '+(state||''); ledTxt.textContent=txt; }

  // ===== 发送 =====
  function buildUrl(){
    const tpl = (S.tpl || '/servo?x={x}&y={y}').trim() || '/servo?x={x}&y={y}';
    const t = tpl.replace('{x}',S.x).replace('{y}',S.y);
    if(/^https?:\/\//i.test(t)) return t;
    const base = location.protocol.indexOf('http')===0 ? location.origin : '';
    return base + (t.charAt(0)==='/' ? t : '/'+t);
  }
  let inflight=false;
  function send(force){
    const key=S.x+','+S.y;
    if(!force && (key===S.lastSent || inflight)) return;
    if(S.test){ S.lastSent=key; setLed('ok','测试模式（没真发）'); addLog('测试：x='+S.x+' y='+S.y); return; }
    inflight=true; const url=buildUrl();
    // 用 no-cors：ESP8266 的简易服务不返回跨域头，浏览器也能把请求发出去
    fetch(url,{mode:'no-cors',cache:'no-store'})
      .then(()=>{ S.lastSent=key; setLed('ok','已发送 x='+S.x+' y='+S.y); addLog('→ x='+S.x+' y='+S.y,true); })
      .catch(()=>{ setLed('err','发送失败'); addLog('✘ 发不到，检查是否连着板子的WiFi',false); })
      .finally(()=>{ inflight=false; });
  }

  // ===== 摇杆 =====
  let dragging=false;
  function joyMove(e){
    const r=joy.getBoundingClientRect(), cx=r.left+r.width/2, cy=r.top+r.height/2;
    const p=e.touches?e.touches[0]:e;
    let dx=(p.clientX-cx)/(r.width/2), dy=(p.clientY-cy)/(r.height/2);
    const m=Math.hypot(dx,dy); if(m>1){dx/=m; dy/=m;}
    S.joyX=dx; S.joyY=dy; render();
  }
  joy.addEventListener('pointerdown',e=>{ dragging=true; joy.setPointerCapture(e.pointerId); joyMove(e); e.preventDefault(); });
  joy.addEventListener('pointermove',e=>{ if(dragging) joyMove(e); });
  function joyEnd(){ dragging=false; S.joyX=0; S.joyY=0; render(); }
  joy.addEventListener('pointerup',joyEnd); joy.addEventListener('pointercancel',joyEnd);

  // 摇杆驱动角度（持续按住方向键同样生效）
  const keys={};
  let lastT=performance.now();
  function loop(t){
    const dt=Math.min(0.05,(t-lastT)/1000); lastT=t;
    let jx=S.joyX, jy=S.joyY;
    if(keys.ArrowLeft) jx-=1; if(keys.ArrowRight) jx+=1;
    if(keys.ArrowUp) jy-=1; if(keys.ArrowDown) jy+=1;
    if(jx||jy){
      const nx=clamp(S.x+jx*S.spd*dt,0,180), ny=clamp(S.y+jy*S.spd*dt,0,180);
      if(nx!==S.x||ny!==S.y){ S.x=Math.round(nx); S.y=Math.round(ny); render(); send(); }
    }
    requestAnimationFrame(loop);
  }
  requestAnimationFrame(loop);

  // ===== 方向按钮 / 键盘 =====
  function nudge(axis, dir){
    if(axis==='x') S.x=clamp(S.x+dir*S.step,0,180); else S.y=clamp(S.y+dir*S.step,0,180);
    render(); send(true);
  }
  document.querySelectorAll('.pbtn[data-d]').forEach(b=>{
    b.addEventListener('click',()=>{ const d=b.dataset.d; nudge(d[0], d[1]==='+'?1:-1); });
  });
  window.addEventListener('keydown',e=>{
    if(e.target.tagName==='INPUT') return;
    if(e.code==='Space'){ e.preventDefault(); center(); return; }
    if(['ArrowUp','ArrowDown','ArrowLeft','ArrowRight'].includes(e.key)){ e.preventDefault(); keys[e.key]=true; }
  });
  window.addEventListener('keyup',e=>{ keys[e.key]=false; });

  function center(){ S.x=90; S.y=90; render(); send(true); addLog('回中：90 / 90'); }
  $('btnCenter').addEventListener('click',center);

  // ===== 步进 =====
  function renderSteps(){
    const box=$('steps'); box.innerHTML='';
    [1,5,10].forEach(v=>{ const b=document.createElement('button'); b.textContent=v; b.className=v===S.step?'on':''; b.onclick=()=>{S.step=v; renderSteps();}; box.appendChild(b); });
  }
  renderSteps();

  // ===== 设置 =====
  const hostBox=$('hostNote');
  if(location.protocol.indexOf('http')===0){
    hostBox.textContent='当前地址：'+location.host+'（网页由板子自己发出，指令直接发给它）';
  }else{
    hostBox.textContent='本地文件打开：模板里请填完整网址，例如 http://192.168.1.93/servo?x={x}&y={y}';
  }
  $('tpl').addEventListener('input',e=>{ S.tpl=e.target.value.trim(); });
  $('spd').addEventListener('input',e=>{ S.spd=+e.target.value; $('spdV').textContent=S.spd; });
  $('swTest').addEventListener('click',()=>{
    S.test=!S.test; $('swTest').className='sw'+(S.test?' on':'');
    $('swTestTxt').textContent=S.test?'测试模式：开（不会真发）':'测试模式：关（真发到 ESP8266）';
    if(S.test) setLed('ok','测试模式（没真发）'); else setLed('','未发送');
  });
  document.querySelectorAll('[data-set]').forEach(b=>b.addEventListener('click',()=>{ S.x=+b.dataset.set; render(); send(true); }));
  document.querySelectorAll('[data-sety]').forEach(b=>b.addEventListener('click',()=>{ S.y=+b.dataset.sety; render(); send(true); }));
  $('btnSendNow').addEventListener('click',()=>send(true));

  render(); addLog('页面就绪：x=90 y=90（两轴开机都是 90°）');
})();
</script>
</body>
</html>
)HTMLDOC";
