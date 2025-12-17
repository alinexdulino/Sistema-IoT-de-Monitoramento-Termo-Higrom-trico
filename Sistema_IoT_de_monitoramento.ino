#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <Adafruit_AHTX0.h>


// ----- CONFIGURAÇÕES DO WIFI -----
const char* ssid = "WIFI DE SUA RESIDÊNCIA";     // <--- COLOQUE SEU WIFI AQUI
const char* password = "SENHA DO WIFI";    // <--- COLOQUE SUA SENHA AQUI


// ----- OBJETOS -----
Adafruit_AHTX0 aht;
WebServer server(80); // Cria o servidor na porta 80


// ----- FUNÇÃO QUE GERA O HTML -----
String getHTML(float temp, float hum) {
  String html = R"rawliteral(
<!DOCTYPE html>
<html lang="pt-br">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<meta http-equiv="refresh" content="5">


<title>Monitor Ambiental</title>


<style>
body {
  font-family: 'Segoe UI', Arial, sans-serif;
  background: linear-gradient(135deg, #0f2027, #203a43, #2c5364);
  color: #fff;
  margin: 0;
  padding: 0;
}


.container {
  max-width: 420px;
  margin: 40px auto;
  background: #ffffff;
  color: #333;
  border-radius: 15px;
  padding: 25px;
  box-shadow: 0 10px 25px rgba(0,0,0,0.3);
}


h1 {
  text-align: center;
  margin-bottom: 10px;
}


.subtitle {
  text-align: center;
  font-size: 14px;
  color: #666;
  margin-bottom: 25px;
}


.card {
  background: #f7f7f7;
  border-radius: 12px;
  padding: 20px;
  margin-bottom: 15px;
  text-align: center;
}


.icon {
  font-size: 40px;
}


.value {
  font-size: 36px;
  font-weight: bold;
}


.unit {
  font-size: 18px;
  color: #555;
}


.time {
  text-align: center;
  font-size: 13px;
  color: #777;
  margin-top: 10px;
}


.history {
  margin-top: 20px;
}


.history h3 {
  margin-bottom: 10px;
  font-size: 16px;
}


.history ul {
  list-style: none;
  padding: 0;
  max-height: 120px;
  overflow-y: auto;
}


.history li {
  font-size: 13px;
  padding: 5px 0;
  border-bottom: 1px solid #ddd;
}
</style>


<script>
function updateHistory() {
  const now = new Date();
  const time = now.toLocaleTimeString();


  const temp = ")rawliteral" + String(temp,1) + R"rawliteral(";
  const hum  = ")rawliteral" + String(hum,1) + R"rawliteral(";


  const list = document.getElementById("historyList");
  const item = document.createElement("li");
  item.textContent = time + " → 🌡 " + temp + "°C | 💧 " + hum + "%";


  list.prepend(item);


  if (list.children.length > 10) {
    list.removeChild(list.lastChild);
  }


  document.getElementById("time").innerHTML = "Última leitura: " + time;
}


window.onload = updateHistory;
</script>
</head>


<body>
  <div class="container">
    <h1>Monitor Ambiental</h1>
   


    <div class="card">
      <div class="icon">🌡</div>
      <div class="value">)rawliteral" + String(temp,1) + R"rawliteral(</div>
      <div class="unit">°C</div>
    </div>


    <div class="card">
      <div class="icon">💧</div>
      <div class="value">)rawliteral" + String(hum,1) + R"rawliteral(</div>
      <div class="unit">%</div>
    </div>


    <div class="time" id="time"></div>


    <div class="history">
      <h3>Histórico de leituras</h3>
      <ul id="historyList"></ul>
    </div>
  </div>
</body>
</html>
)rawliteral";


  return html;
}


// ----- FUNÇÃO QUE RESPONDE AO NAVEGADOR -----
void handleRoot() {
  sensors_event_t humidity, temp;
  aht.getEvent(&humidity, &temp); // Lê o sensor


  // Envia o HTML com os valores lidos
  server.send(200, "text/html", getHTML(temp.temperature, humidity.relative_humidity));
 
  // Mostra no Serial também para debug
  Serial.println("Página atualizada pelo navegador!");
}


void setup() {
  Serial.begin(115200);
 
  // 1. Inicia Sensor
  if (!aht.begin()) {
    Serial.println("ERRO: AHT30 não encontrado!");
    while (1) delay(10);
  }


  // 2. Conecta WiFi
  Serial.print("Conectando ao WiFi");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
 
  Serial.println("");
  Serial.print("Conectado! IP: ");
  Serial.println(WiFi.localIP()); // <--- ESTE É O ENDEREÇO QUE VOCÊ VAI ACESSAR


  // 3. Define a rota do site
  server.on("/", handleRoot);
 
  // 4. Inicia o servidor
  server.begin();
  Serial.println("Servidor Web iniciado!");
}


void loop() {
  // Mantém o servidor ouvindo os pedidos
  server.handleClient();
}

