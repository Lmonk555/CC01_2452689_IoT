// On-device web server (T07): the S3 is its own access point, page at http://192.168.4.1
#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include "../../shared/protocol.h"
#include "config.h"
#include "global.h"
#include "tasks.h"

static WebServer server(80);

static const char PAGE[] PROGMEM = R"HTML(<!DOCTYPE html>
<html><head><meta charset="UTF-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Room Monitor</title>
<style>
*{box-sizing:border-box}
body{margin:0;background:white;color:#192739;font:16px "Segoe UI",Arial,sans-serif}
main{max-width:500px;margin:clamp(24px,7vh,70px) auto;padding:0 16px;text-align:center}
h1{font-size:28px;letter-spacing:-1px;margin:0 0 24px}
section{border:1px solid #dbe2e9;border-radius:18px;box-shadow:0 4px 14px #1e344709;margin:14px 0;padding:21px 12px}
.pair{display:grid;grid-template-columns:1fr 1fr}
.pair>div+div{border-left:1px solid #dbe2e9}
b{display:block;font-size:clamp(24px,7vw,36px);margin-top:12px;letter-spacing:-1px}
small,footer{color:#526377;font-size:13px}
small{display:block;margin-top:4px}
.status{display:flex;align-items:center;justify-content:space-between;padding:18px 22px;font-weight:600}
#lvl{font-size:21px}
.controls{font-size:14px;font-weight:700;letter-spacing:1.5px}
button{display:block;width:86%;max-width:164px;margin:13px auto 0;border:0;border-radius:25px;background:#64748b;color:white;font:bold 16px Arial;min-height:48px;cursor:pointer}
.green{background:#087948}.red{background:#c42d40}.amber{background:#f8b735;color:#422700}
button:disabled{opacity:.65;cursor:wait}
footer{border-top:1px solid #e4e9ef;padding-top:16px;margin-top:20px}
</style></head><body>
<main>
<h1>Room Monitor</h1>
<section class="pair">
<div>Temperature<small>average of 10</small><b id="t">--</b></div>
<div>Humidity<small>average of 10</small><b id="h">--</b></div>
</section>
<section class="status"><span>Status</span><span id="lvl" role="status">--</span></section>
<section>
<div class="pair controls">
<div>FAN<button id="fan" disabled>--</button></div>
<div>MODE<button id="mode" disabled>--</button></div>
</div>
<footer>Relay (C6): <span id="relay">--</span> | Link: <span id="link">--</span> | lost <span id="lost">0</span>/<span id="rx">0</span></footer>
</section>
</main>
<script>
const el=id=>document.getElementById(id);
const fanBtn=el('fan'), modeBtn=el('mode');
let state, pending=false, revision=0;
function show(d){
  state=d;
  el('t').textContent=d.valid?d.temp.toFixed(1)+' °C':'--';
  el('h').textContent=d.valid?d.hum.toFixed(1)+' %':'--';
  const level=d.valid?d.level:3;
  el('lvl').textContent=['Normal','⚠ Caution!','⚠ Danger!','Sensor error'][level];
  el('lvl').style.color=['#087948','#945000','#ba2137','#ba2137'][level];
  el('lvl').parentNode.style.background=['#effbf4','#fff8e5','#fff1f3','#fff1f3'][level];
  fanBtn.textContent=d.fan?'ON':'OFF';
  fanBtn.className=d.fan?'green':'red';
  fanBtn.setAttribute('aria-label',d.fan?'Fan ON, turn off':'Fan OFF, turn on');
  modeBtn.textContent=d.auto?'AUTO':'MANUAL';
  modeBtn.className=d.auto?'green':'amber';
  modeBtn.setAttribute('aria-label',d.auto?'Auto mode, switch to manual':'Manual mode, switch to auto');
  el('relay').textContent=d.relay?'ON':'OFF';
  el('link').textContent=d.link?'OK':'LOST';
  el('lost').textContent=d.lost;
  el('rx').textContent=d.rx;
  fanBtn.disabled=modeBtn.disabled=false;
}
async function update(path='state'){
  if(pending)return;
  if(path!=='state')pending=fanBtn.disabled=modeBtn.disabled=true;
  const id=++revision;
  const controller=new AbortController();
  const timer=setTimeout(()=>controller.abort(),3500);
  try{
    const r=await fetch('/api/'+path,{cache:'no-store',signal:controller.signal});
    if(!r.ok)throw Error();
    const data=await r.json();
    if(id===revision)show(data);
  }catch(e){
    if(id===revision){
      fanBtn.disabled=modeBtn.disabled=true;
      el('lvl').textContent='S3 offline';
      for(const k of ['t','h','relay','link','fan','mode'])el(k).textContent='--';
    }
  }finally{clearTimeout(timer);if(id===revision)pending=false;}
}
fanBtn.onclick=()=>update('fan?on='+(state.fan?0:1));
modeBtn.onclick=()=>update('auto?on='+(state.auto?0:1));
update();
setInterval(()=>update(),2000);
</script></body></html>)HTML";

static void handleState() {
  State s = getState();
  char buf[220];
  snprintf(buf, sizeof buf,
           "{\"temp\":%.1f,\"hum\":%.1f,\"valid\":%d,\"level\":%d,\"fan\":%d,\"auto\":%d,"
           "\"relay\":%d,\"link\":%d,\"rx\":%u,\"lost\":%u}",
           s.valid ? s.temp : 0.0, s.valid ? s.hum : 0.0, s.valid, s.level, s.fan, s.autoMode, s.relay, s.link,
           (unsigned)s.rx, (unsigned)s.lost);
  server.send(200, "application/json", buf);
}

void startAP() {
  WiFi.mode(WIFI_AP_STA);
  if (!WiFi.softAP(AP_SSID, AP_PASS, NOW_CHANNEL)) Serial.println("[WEB] softAP failed");
  Serial.print("[WEB] AP IP address: ");
  Serial.println(WiFi.softAPIP());
}

void webInit() {
  server.on("/", HTTP_GET, []() { server.send_P(200, "text/html", PAGE); });
  server.on("/api/state", HTTP_GET, handleState);
  server.on("/api/fan", HTTP_GET, []() { setFan(server.arg("on") == "1"); handleState(); });
  server.on("/api/auto", HTTP_GET, []() { setAuto(server.arg("on") == "1"); handleState(); });
  server.begin();
}

void web_task(void *pv) {
  while (1) {
    server.handleClient();
    vTaskDelay(pdMS_TO_TICKS(5));
  }
}
