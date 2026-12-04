#include "web_dashboard.h"
#include <WiFi.h>
#include <WebServer.h>
#include "config.h"
#include "storage.h"
#include "timer_logic.h"

static WebServer server(80);

static const char DASHBOARD_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="vi">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>Kiosk Admin Dashboard</title>
  <style>
    * { box-sizing: border-box; font-family: Arial, sans-serif; }
    body { margin: 0; padding: 16px; background: #f4f6f9; color: #222; }
    .card { max-width: 480px; margin: 0 auto; background: #fff; border-radius: 12px; padding: 20px; box-shadow: 0 2px 10px rgba(0,0,0,0.08); }
    h2 { margin: 0 0 6px; font-size: 20px; text-align: center; }
    .sub { text-align: center; color: #666; font-size: 13px; margin-bottom: 18px; }
    .total-box { background: #eef4ff; border-radius: 8px; padding: 12px; text-align: center; margin-bottom: 18px; }
    .total-num { font-size: 30px; font-weight: bold; color: #1a56db; }
    .row { margin-bottom: 14px; }
    .label { display: flex; justify-content: space-between; font-size: 14px; font-weight: bold; margin-bottom: 5px; }
    .bar-bg { width: 100%; height: 18px; background: #e5e7eb; border-radius: 9px; overflow: hidden; }
    .bar { height: 100%; width: 0%; transition: width 0.4s ease; }
    .g { background: #16a34a; }
    .o { background: #eab308; }
    .b { background: #dc2626; }
    .actions { display: flex; gap: 10px; margin-top: 22px; }
    button, a.btn { flex: 1; padding: 11px; border: none; border-radius: 8px; font-size: 14px; font-weight: bold; cursor: pointer; text-align: center; text-decoration: none; color: #fff; }
    .btn-csv { background: #2563eb; }
    .btn-rst { background: #dc2626; }
    .status { text-align: center; font-size: 12px; color: #6b7280; margin-top: 14px; }
  </style>
</head>
<body>
  <div class="card">
    <h2>Smart Feedback Kiosk</h2>
    <div class="sub">Bang thong ke noi bo (ESP32 SoftAP)</div>

    <div class="total-box">
      <div>Tong luot danh gia</div>
      <div class="total-num" id="total">0</div>
    </div>

    <div class="row">
      <div class="label"><span>TOT</span><span id="goodTxt">0 (0%)</span></div>
      <div class="bar-bg"><div class="bar g" id="goodBar"></div></div>
    </div>

    <div class="row">
      <div class="label"><span>KHA</span><span id="okTxt">0 (0%)</span></div>
      <div class="bar-bg"><div class="bar o" id="okBar"></div></div>
    </div>

    <div class="row">
      <div class="label"><span>TE</span><span id="badTxt">0 (0%)</span></div>
      <div class="bar-bg"><div class="bar b" id="badBar"></div></div>
    </div>

    <div class="actions">
      <a class="btn btn-csv" href="/export">Tai file CSV</a>
      <button class="btn-rst" onclick="resetData()">Reset du lieu</button>
    </div>

    <div class="status" id="status">Tu dong cap nhat moi 2 giay...</div>
  </div>

  <script>
    function pct(val, total) {
      return total === 0 ? 0 : Math.round((val * 100) / total);
    }

    async function fetchStats() {
      try {
        const res = await fetch('/api/stats');
        const d = await res.json();
        const t = d.total;
        const gp = pct(d.good, t), op = pct(d.ok, t), bp = pct(d.bad, t);

        document.getElementById('total').textContent = t;
        document.getElementById('goodTxt').textContent = d.good + ' (' + gp + '%)';
        document.getElementById('okTxt').textContent   = d.ok   + ' (' + op + '%)';
        document.getElementById('badTxt').textContent  = d.bad  + ' (' + bp + '%)';

        document.getElementById('goodBar').style.width = gp + '%';
        document.getElementById('okBar').style.width   = op + '%';
        document.getElementById('badBar').style.width  = bp + '%';
        document.getElementById('status').textContent  = 'Cap nhat luc: ' + new Date().toLocaleTimeString();
      } catch (e) {
        document.getElementById('status').textContent  = 'Mat ket noi voi ESP32...';
      }
    }

    async function resetData() {
      if (!confirm('Xoa toan bo du lieu danh gia ve 0?')) return;
      try {
        await fetch('/api/reset', { method: 'POST' });
        fetchStats();
      } catch (e) {
        alert('Khong the ket noi den ESP32!');
      }
    }

    fetchStats();
    setInterval(fetchStats, 2000);
  </script>
</body>
</html>
)rawliteral";

static void handleRoot() {
  server.send_P(200, "text/html", DASHBOARD_HTML);
}

static void handleApiStats() {
  FeedbackData d = storageGet();
  uint32_t total = d.good + d.ok + d.bad;
  char json[128];
  snprintf(json, sizeof(json),
           "{\"good\":%lu,\"ok\":%lu,\"bad\":%lu,\"total\":%lu}",
           (unsigned long)d.good,
           (unsigned long)d.ok,
           (unsigned long)d.bad,
           (unsigned long)total);
  server.send(200, "application/json", json);
}

static void handleApiReset() {
  storageReset();
  timerStartBuzzer(350);
  Serial.println("[WEB] Admin da Reset du lieu tu xa qua Dashboard!");
  server.send(200, "application/json", "{\"status\":\"ok\"}");
}

static void handleExportCsv() {
  FeedbackData d = storageGet();
  uint32_t total = d.good + d.ok + d.bad;
  String csv = "Muc_Danh_Gia,So_Luot\n";
  csv += "TOT," + String(d.good) + "\n";
  csv += "KHA," + String(d.ok) + "\n";
  csv += "TE," + String(d.bad) + "\n";
  csv += "TONG," + String(total) + "\n";

  server.sendHeader("Content-Disposition", "attachment; filename=\"feedback_report.csv\"");
  server.send(200, "text/csv", csv);
}

void webDashboardInit() {
  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASSWORD);

  server.on("/", HTTP_GET, handleRoot);
  server.on("/api/stats", HTTP_GET, handleApiStats);
  server.on("/api/reset", HTTP_POST, handleApiReset);
  server.on("/export", HTTP_GET, handleExportCsv);
  server.begin();

  Serial.print("[WIFI] Da phat Wi-Fi AP: ");
  Serial.print(AP_SSID);
  Serial.print(" | IP Dashboard: http://");
  Serial.println(WiFi.softAPIP());
}

void webDashboardUpdate() {
  server.handleClient();
}