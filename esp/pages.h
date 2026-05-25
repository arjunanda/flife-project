#pragma once

// Only include this file from handlers.cpp to avoid duplicate PROGMEM symbols.
// Logo is served from /logo endpoint (see logo.h + handlers.cpp).

static const char LOGIN_PAGE[] PROGMEM = R"rawliteral(
<!DOCTYPE html><html><head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>FLife Login</title>
<style>
  :root{--accent:#2d3db5;--accent2:#1e2d8a;--text:#111827;--muted:#6b7280;
        --border:#e5e7eb;--surface:#ffffff;--bg:#f3f4f6;--input:#f9fafb;--danger:#dc2626}
  *{box-sizing:border-box;margin:0;padding:0}
  body{font-family:-apple-system,BlinkMacSystemFont,'Segoe UI',Arial,sans-serif;
       background:linear-gradient(135deg,#f0f4ff,#e8ecff);
       display:flex;justify-content:center;align-items:center;min-height:100vh}
  .card{background:var(--surface);width:340px;border-radius:16px;
        box-shadow:0 1px 3px rgba(0,0,0,.1),0 4px 16px rgba(45,61,181,.08),0 0 0 1px rgba(45,61,181,.1);
        padding:40px 36px;position:relative;overflow:hidden}
  .card::before{content:'';position:absolute;top:0;left:0;right:0;
        height:4px;background:linear-gradient(90deg,var(--accent),#5b6ee8)}
  .logo{display:block;width:200px;margin:0 auto 20px}
  .divider{display:flex;align-items:center;gap:10px;margin:0 0 24px;
           color:var(--muted);font-size:12px}
  .divider::before,.divider::after{content:'';flex:1;height:1px;background:var(--border)}
  .form-group{margin-bottom:16px}
  .form-group label{display:block;font-size:11px;font-weight:700;letter-spacing:.8px;
                    text-transform:uppercase;color:var(--muted);margin-bottom:6px}
  input{width:100%;padding:11px 14px;background:var(--input);border:1.5px solid var(--border);
        border-radius:9px;color:var(--text);font-size:14px;outline:none;transition:border .2s,box-shadow .2s}
  input:focus{border-color:var(--accent);box-shadow:0 0 0 3px rgba(45,61,181,.12)}
  button{width:100%;padding:13px;background:var(--accent);color:#fff;border:none;
         border-radius:9px;cursor:pointer;font-size:15px;font-weight:700;letter-spacing:.3px;
         margin-top:8px;transition:background .2s;box-shadow:0 2px 8px rgba(45,61,181,.3)}
  button:hover{background:var(--accent2)}
  .err{color:var(--danger);text-align:center;font-size:13px;margin-top:12px;
       padding:8px;background:#fef2f2;border:1px solid #fecaca;border-radius:6px}
</style></head><body>
<div class="card">
  <img class="logo" src="/logo" alt="FLife">
  <div class="divider">Masuk ke sistem</div>
  <form method="POST" action="/login">
    <div class="form-group">
      <label>Username</label>
      <input type="text" name="user" placeholder="Username" autocomplete="username" required>
    </div>
    <div class="form-group">
      <label>Password</label>
      <input type="password" name="pass" placeholder="Password" autocomplete="current-password" required>
    </div>
    <button type="submit">Masuk</button>
  </form>
  %ERROR%
</div>
</body></html>
)rawliteral";

static const char DASHBOARD_PAGE[] PROGMEM = R"rawliteral(
<!DOCTYPE html><html><head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>FLife</title>
<style>
  :root{--accent:#2d3db5;--accent2:#1e2d8a;--text:#111827;--muted:#6b7280;
        --border:#e5e7eb;--ok:#059669;--warn:#d97706;--surface:#ffffff;
        --bg:#f3f4f6;--input:#f9fafb;--danger:#dc2626;
        --shadow:0 1px 3px rgba(0,0,0,.1),0 4px 16px rgba(45,61,181,.08)}
  *{box-sizing:border-box;margin:0;padding:0}
  body{font-family:-apple-system,BlinkMacSystemFont,'Segoe UI',Arial,sans-serif;
       background:var(--bg);color:var(--text);min-height:100vh}
  .topbar{background:var(--surface);border-bottom:1px solid var(--border);
          padding:12px 24px;display:flex;align-items:center;justify-content:space-between;
          box-shadow:0 1px 4px rgba(0,0,0,.06);position:sticky;top:0;z-index:10}
  .logo{height:40px}
  .btn-out{font-size:13px;color:var(--muted);background:none;border:1.5px solid var(--border);
           border-radius:7px;padding:6px 14px;cursor:pointer;font-weight:600;transition:all .2s}
  .btn-out:hover{color:var(--danger);border-color:#fca5a5;background:#fef2f2}
  .content{padding:20px 24px;max-width:860px;margin:0 auto}
  .status-card{background:var(--surface);border-radius:12px;padding:16px 20px;
               margin-bottom:16px;border:1px solid var(--border);box-shadow:var(--shadow);
               display:flex;align-items:center;justify-content:space-between;flex-wrap:wrap;gap:12px}
  .status-card h3{font-size:11px;text-transform:uppercase;letter-spacing:1px;
                  color:var(--muted);font-weight:700;margin-bottom:4px}
  .badge-ok{font-size:12px;color:var(--ok);background:#ecfdf5;border:1px solid #a7f3d0;
            border-radius:20px;padding:4px 10px;font-weight:600}
  #status{font-size:13px;color:var(--ok);font-weight:600;padding:4px 12px;
          background:#ecfdf5;border:1px solid #a7f3d0;border-radius:20px;transition:all .3s}
  .motors-grid{display:grid;grid-template-columns:repeat(auto-fill,minmax(240px,1fr));gap:14px;margin-bottom:14px}
  .motor-card{background:var(--surface);border-radius:12px;padding:18px 20px;
              border:1px solid var(--border);box-shadow:var(--shadow);transition:box-shadow .2s}
  .motor-card:hover{box-shadow:0 4px 20px rgba(45,61,181,.12)}
  .motor-card h3{font-size:13px;font-weight:700;color:var(--accent);text-transform:uppercase;
                 letter-spacing:.8px;margin-bottom:0;display:flex;align-items:center;gap:8px}
  .motor-card h3::before{content:'';width:8px;height:8px;border-radius:50%;
                         background:var(--accent);display:inline-block}
  .field{margin-bottom:10px}
  .field label{font-size:10px;font-weight:700;letter-spacing:.8px;text-transform:uppercase;
               color:var(--muted);display:block;margin-bottom:4px}
  .field input{width:100%;padding:8px 10px;background:var(--input);border:1.5px solid var(--border);
               border-radius:7px;color:var(--text);font-size:14px;outline:none;transition:border .2s}
  .field input:focus{border-color:var(--accent)}
  .btn-row{display:flex;gap:6px;flex-wrap:wrap;margin-top:12px}
  .btn{padding:7px 12px;border:none;border-radius:7px;cursor:pointer;
       font-size:12px;font-weight:700;transition:opacity .2s,transform .1s}
  .btn:active{transform:scale(.95)}
  .btn:hover{opacity:.85}
  .btn-fwd{background:var(--accent);color:#fff}
  .btn-bwd{background:var(--warn);color:#fff}
  .btn-stp{background:#e5e7eb;color:#374151}
  .btn-all{width:100%;padding:13px;background:var(--accent);color:#fff;border:none;
           border-radius:10px;cursor:pointer;font-size:14px;font-weight:700;
           box-shadow:0 2px 8px rgba(45,61,181,.3);transition:background .2s}
  .btn-all:hover{background:var(--accent2)}
  .card-top{display:flex;align-items:center;justify-content:space-between;margin-bottom:14px}
  .card-top h3{margin-bottom:0}
  .ord-wrap{display:flex;align-items:center;gap:5px}
  .ord-lbl{font-size:10px;font-weight:700;text-transform:uppercase;letter-spacing:.5px;color:var(--muted)}
  .ord-inp{width:42px;padding:4px 6px;text-align:center;background:var(--input);
           border:1.5px solid var(--border);border-radius:6px;color:var(--text);
           font-size:13px;font-weight:700;outline:none;transition:border .2s}
  .ord-inp:focus{border-color:var(--accent)}
</style></head><body>
<div class="topbar">
  <img class="logo" src="/logo" alt="FLife">
  <a href="/logout"><button class="btn-out">Logout</button></a>
</div>
<div class="content">
  <div class="status-card">
    <div>
      <h3>System Status</h3>
      <span style="font-size:13px;color:var(--text)">192.168.4.1 &nbsp;|&nbsp; FLife-WiFi</span>
    </div>
    <div style="display:flex;gap:8px;flex-wrap:wrap;align-items:center">
      <span class="badge-ok">&#10003; WiFi Connected</span>
      <span id="status">Ready</span>
    </div>
  </div>
  <div class="motors-grid">
    <div class="motor-card">
      <div class="card-top">
        <h3>Motor 1</h3>
        <div class="ord-wrap"><span class="ord-lbl">Urutan</span>
          <input type="number" id="m1o" value="1" min="1" max="3" class="ord-inp" onchange="reord(1)"></div>
      </div>
      <div class="field"><label>Steps</label>
        <input type="number" id="m1s" value="200" min="1" max="%MAX_STEP%"></div>
      <div class="field"><label>Speed (steps/s)</label>
        <input type="number" id="m1v" value="100" min="1" max="%MAX_SPEED%"></div>
      <div class="btn-row">
        <button class="btn btn-fwd" onclick="run(1,'fwd')">&#9654; Fwd</button>
        <button class="btn btn-bwd" onclick="run(1,'bwd')">&#9664; Bwd</button>
        <button class="btn btn-stp" onclick="run(1,'stop')">&#9632; Stop</button>
      </div>
    </div>
    <div class="motor-card">
      <div class="card-top">
        <h3>Motor 2</h3>
        <div class="ord-wrap"><span class="ord-lbl">Urutan</span>
          <input type="number" id="m2o" value="2" min="1" max="3" class="ord-inp" onchange="reord(2)"></div>
      </div>
      <div class="field"><label>Steps</label>
        <input type="number" id="m2s" value="200" min="1" max="%MAX_STEP%"></div>
      <div class="field"><label>Speed (steps/s)</label>
        <input type="number" id="m2v" value="100" min="1" max="%MAX_SPEED%"></div>
      <div class="btn-row">
        <button class="btn btn-fwd" onclick="run(2,'fwd')">&#9654; Fwd</button>
        <button class="btn btn-bwd" onclick="run(2,'bwd')">&#9664; Bwd</button>
        <button class="btn btn-stp" onclick="run(2,'stop')">&#9632; Stop</button>
      </div>
    </div>
    <div class="motor-card">
      <div class="card-top">
        <h3>Motor 3</h3>
        <div class="ord-wrap"><span class="ord-lbl">Urutan</span>
          <input type="number" id="m3o" value="3" min="1" max="3" class="ord-inp" onchange="reord(3)"></div>
      </div>
      <div class="field"><label>Steps</label>
        <input type="number" id="m3s" value="200" min="1" max="%MAX_STEP%"></div>
      <div class="field"><label>Speed (steps/s)</label>
        <input type="number" id="m3v" value="100" min="1" max="%MAX_SPEED%"></div>
      <div class="btn-row">
        <button class="btn btn-fwd" onclick="run(3,'fwd')">&#9654; Fwd</button>
        <button class="btn btn-bwd" onclick="run(3,'bwd')">&#9664; Bwd</button>
        <button class="btn btn-stp" onclick="run(3,'stop')">&#9632; Stop</button>
      </div>
    </div>
  </div>
  <button class="btn-all" onclick="runAll()">&#9654; Jalankan Semua</button>
</div>
<script>
var prev={1:1,2:2,3:3};
function reord(n){
  var v=parseInt(document.getElementById('m'+n+'o').value);
  if(isNaN(v)||v<1||v>3){document.getElementById('m'+n+'o').value=prev[n];return;}
  if(v===prev[n])return;
  for(var i=1;i<=3;i++){
    if(i!==n&&prev[i]===v){
      document.getElementById('m'+i+'o').value=prev[n];
      prev[i]=prev[n];
      break;
    }
  }
  prev[n]=v;
}
function setSt(msg,ok){
  var el=document.getElementById('status');
  el.style.background=ok?'#ecfdf5':'#fffbeb';
  el.style.borderColor=ok?'#a7f3d0':'#fde68a';
  el.style.color=ok?'#059669':'#d97706';
  el.innerText=msg;
}
function run(n,dir){
  var s=document.getElementById('m'+n+'s').value;
  var v=document.getElementById('m'+n+'v').value;
  fetch('/motor?m='+n+'&dir='+dir+'&steps='+s+'&speed='+v)
    .then(function(r){return r.text();})
    .then(function(t){setSt('M'+n+': '+t,true);})
    .catch(function(){setSt('Error M'+n,false);});
}
function runAll(){
  var ms=[
    {n:1,o:parseInt(document.getElementById('m1o').value)||1},
    {n:2,o:parseInt(document.getElementById('m2o').value)||2},
    {n:3,o:parseInt(document.getElementById('m3o').value)||3}
  ];
  ms.sort(function(a,b){return a.o-b.o||a.n-b.n;});
  setSt('Running...',false);
  var i=0;
  function next(){
    if(i>=ms.length){setSt('Semua selesai',true);return;}
    var m=ms[i++];
    var s=document.getElementById('m'+m.n+'s').value;
    var v=document.getElementById('m'+m.n+'v').value;
    fetch('/motor?m='+m.n+'&dir=fwd&steps='+s+'&speed='+v)
      .then(function(r){return r.text();})
      .then(function(t){setSt('M'+m.n+': '+t,false);next();})
      .catch(function(){setSt('Error M'+m.n,false);next();});
  }
  next();
}
</script>
</body></html>
)rawliteral";
