
#include <WiFi.h>
#include <WebServer.h>

const char* ap_ssid = "ESP32_Scanner";
const char* ap_password = "12345678";

WebServer server(80);

String getSecurity(wifi_auth_mode_t security) {
  if (security == WIFI_AUTH_OPEN)
    return "Open";
  return "Secured";
}

void handleRoot() {
  String html = R"rawliteral(
  <!DOCTYPE html>
  <html>
  <head>
    <title>ESP32 WiFi Scanner</title>
    <meta name="viewport" content="width=device-width, initial-scale=1">

    <style>
      body {
        background: #101827;
        color: white;
        font-family: Arial;
        text-align: center;
        padding: 20px;
      }

      .card {
        background: #1e293b;
        padding: 20px;
        border-radius: 15px;
        max-width: 600px;
        margin: auto;
      }

      button {
        background: #0ea5e9;
        color: white;
        border: none;
        padding: 12px 25px;
        border-radius: 8px;
        cursor: pointer;
      }

      table {
        width: 100%;
        margin-top: 20px;
        border-collapse: collapse;
      }

      td, th {
        padding: 12px 5px;
        border-bottom: 1px solid #475569;
      }

      th { color: #38bdf8; }

      .signal { color: #4ade80; }
    </style>
  </head>

  <body>
    <h1>ESP32 WiFi Scanner</h1>

    <div class="card">
      <h3>Nearby WiFi Networks</h3>

      <button onclick="scan()">Scan Networks</button>

      <p id="count">Press scan to find networks</p>

      <table>
        <thead>
          <tr>
            <th>WiFi Name</th>
            <th>Signal</th>
            <th>Security</th>
          </tr>
        </thead>
        <tbody id="networks"></tbody>
      </table>
    </div>

    <script>
      async function scan() {
        document.getElementById("count").innerText =
          "Scanning nearby networks...";

        try {
          const response = await fetch("/scan");
          const networks = await response.json();

          let html = "";

          networks.forEach(net => {
            html += `<tr>
              <td>${net.ssid}</td>
              <td class="signal">${net.rssi} dBm</td>
              <td>${net.security}</td>
            </tr>`;
          });

          document.getElementById("networks").innerHTML = html;

          document.getElementById("count").innerText =
            networks.length + " networks found";
        }
        catch(error) {
          document.getElementById("count").innerText =
            "Scan failed. Try again.";
        }
      }
    </script>

  </body>
  </html>
  )rawliteral";

  server.send(200, "text/html", html);
}

void handleScan() {
  int count = WiFi.scanNetworks();

  String json = "[";

  for (int i = 0; i < count; i++) {
    if (i > 0) json += ",";

    String ssid = WiFi.SSID(i);
    ssid.replace("\\", "\\\\");
    ssid.replace("\"", "\\\"");
    ssid.replace("\n", " ");
    ssid.replace("\r", " ");

    json += "{";
    json += "\"ssid\":\"" + ssid + "\",";
    json += "\"rssi\":" + String(WiFi.RSSI(i)) + ",";
    json += "\"security\":\"" +
            getSecurity(WiFi.encryptionType(i)) + "\"";
    json += "}";
  }

  json += "]";

  server.send(200, "application/json", json);

  WiFi.scanDelete();
}

void setup() {
  Serial.begin(115200);

  WiFi.mode(WIFI_AP_STA);

  WiFi.softAP(ap_ssid, ap_password);

  Serial.println("ESP32 WiFi Scanner Started!");
  Serial.print("Hotspot: ");
  Serial.println(ap_ssid);

  Serial.print("Website: http://");
  Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);
  server.on("/scan", handleScan);

  server.begin();
}

void loop() {
  server.handleClient();
}
