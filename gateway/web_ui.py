"""T10: local monitoring and control page served by the gateway (standard library only)."""
import json
import threading
import time
from collections import deque
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer

PAGE = """<!DOCTYPE html><html><head><meta charset="UTF-8"><title>Gateway</title>
<style>
body{font-family:Segoe UI,Arial,sans-serif;background:#f2f3f5;margin:0;padding:20px;color:#222}
.row{display:flex;gap:16px;flex-wrap:wrap}.card{background:#fff;border-radius:12px;padding:16px;box-shadow:0 2px 8px #0002;flex:1;min-width:260px}
.big{font-size:2em;font-weight:bold}button{margin:4px;padding:8px 16px;border:none;border-radius:16px;background:#1e90ff;color:#fff;cursor:pointer}
#ev{font-family:monospace;font-size:.9em;max-height:220px;overflow:auto}.bad{color:#d00;font-weight:bold}
</style></head><body><h2>IoT Gateway - Room Monitor</h2>
<div class="row">
<div class="card"><div>Temperature</div><div class="big" id="t">--</div><div>Humidity</div><div class="big" id="h">--</div></div>
<div class="card"><div>Fan: <b id="fan">--</b> | Mode: <b id="mode">--</b> | Relay: <b id="relay">--</b> | Link: <b id="link">--</b></div>
<div>Anomaly: <b id="an">--</b></div>
<button onclick="cmd({fan:true})">Fan ON</button><button onclick="cmd({fan:false})">Fan OFF</button><button onclick="cmd({auto:true})">Auto</button></div>
</div>
<div class="card" style="margin-top:16px"><canvas id="c" width="900" height="200" style="width:100%"></canvas>
<small>red: temperature, blue: humidity (last samples)</small></div>
<div class="card" style="margin-top:16px"><b>Events</b><div id="ev"></div></div>
<script>
function cmd(o){fetch('/api/command',{method:'POST',body:JSON.stringify(o)}).then(poll);}
function draw(hs){const c=document.getElementById('c'),g=c.getContext('2d');g.clearRect(0,0,c.width,c.height);
 [['temperature','#d33'],['humidity','#37c']].forEach(([k,col])=>{const v=hs.map(p=>p[k]).filter(x=>x!=null);if(v.length<2)return;
  const lo=Math.min(...v),hi=Math.max(...v)+0.01;g.strokeStyle=col;g.beginPath();
  v.forEach((y,i)=>{const px=i*c.width/(v.length-1),py=c.height-10-(y-lo)/(hi-lo)*(c.height-20);i?g.lineTo(px,py):g.moveTo(px,py)});g.stroke();});}
function poll(){fetch('/api/state').then(r=>r.json()).then(d=>{const s=d.latest;
 t.innerText=s.temperature!=null?s.temperature+' \\u00B0C':'sensor error';h.innerText=s.humidity!=null?s.humidity+' %':'--';
 fan.innerText=s.fan?'ON':'OFF';mode.innerText=s.auto?'AUTO':'MANUAL';relay.innerText=s.relay?'ON':'OFF';link.innerText=s.link?'OK':'LOST';
 an.innerText=s.anomaly?'DETECTED':'none';an.className=s.anomaly?'bad':'';
 ev.innerHTML=d.events.map(e=>'<div>'+e+'</div>').join('');draw(d.history);});}
setInterval(poll,2000);poll();
</script></body></html>"""


class WebUI:
    def __init__(self, port, on_command):
        self.port, self.on_command = port, on_command
        self.latest = {}
        self.history = deque(maxlen=120)
        self.events = deque(maxlen=50)
        self.lock = threading.Lock()

    def update(self, data):
        with self.lock:
            self.latest = dict(data)
            self.history.append({"temperature": data.get("temperature"),
                                 "humidity": data.get("humidity")})

    def log(self, text):
        with self.lock:
            self.events.appendleft(time.strftime("%H:%M:%S ") + text)
        print("EVENT:", text)

    def start(self):
        ui = self

        class Handler(BaseHTTPRequestHandler):
            def _send(self, body, ctype="application/json"):
                self.send_response(200)
                self.send_header("Content-Type", ctype + "; charset=utf-8")
                self.end_headers()
                self.wfile.write(body.encode())

            def do_GET(self):
                if self.path == "/api/state":
                    with ui.lock:
                        body = json.dumps({"latest": ui.latest, "history": list(ui.history),
                                           "events": list(ui.events)})
                    self._send(body)
                else:
                    self._send(PAGE, "text/html")

            def do_POST(self):
                length = int(self.headers.get("Content-Length", 0))
                try:
                    cmd = json.loads(self.rfile.read(length))
                except json.JSONDecodeError:
                    cmd = {}
                cmd = {k: bool(v) for k, v in cmd.items() if k in ("fan", "auto")}
                if cmd:
                    ui.on_command(cmd)
                self._send("{}")

            def log_message(self, *args):
                pass

        server = ThreadingHTTPServer(("127.0.0.1", self.port), Handler)
        threading.Thread(target=server.serve_forever, daemon=True).start()
        print(f"Local page: http://localhost:{self.port}")
