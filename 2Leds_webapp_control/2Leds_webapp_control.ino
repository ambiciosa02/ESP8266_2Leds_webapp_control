#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

/* paramètres connexion wifi à la carte esp8266 */
const char* ssid = "................"; // nom du SSID
const char* password = ".............."; // mot de passe

/* adresse IP et passerelle */
IPAddress local_ip(192, 168, 1, 1);
IPAddress gateway(192, 168, 1, 1);
IPAddress subnet(255, 255, 255, 0);

ESP8266WebServer server(80);

// définition des pins des LED et du statut par défaut
uint8_t LED1pin = 13;
bool LED1status = LOW;
uint8_t LED2pin = D8;
bool LED2status = LOW;

void setup() {
  Serial.begin(115200);
  
  pinMode(LED1pin, OUTPUT);
  pinMode(LED2pin, OUTPUT);
  
  // lancement du serveur WiFi
  WiFi.softAP(ssid, password);
  WiFi.softAPConfig(local_ip, gateway, subnet);
  delay(100);
  
  // définit les fonctions à exécuter suivant les requêtes URL
  server.on("/", handle_OnConnect);
  server.on("/led1on", handle_led1on);
  server.on("/led1off", handle_led1off);
  server.on("/led2on", handle_led2on);
  server.on("/led2off", handle_led2off);
  server.onNotFound(handle_NotFound);
  
  server.begin();
  Serial.println("Serveur HTTP démarré");
}

void loop() {
  server.handleClient();
  
  digitalWrite(LED1pin, LED1status);
  digitalWrite(LED2pin, LED2status);
}

void handle_OnConnect() {
  LED1status = LOW;
  LED2status = LOW;
  Serial.println("GPIO1 Status: OFF | GPIO2 Status: OFF");
  server.send(200, "text/html", SendHTML(LED1status, LED2status));
}

void handle_led1on() {
  LED1status = HIGH;
  Serial.println("GPIO1 Status: ON");
  server.send(200, "text/html", SendHTML(LED1status, LED2status));
}

void handle_led1off() {
  LED1status = LOW;
  Serial.println("GPIO1 Status: OFF");
  server.send(200, "text/html", SendHTML(LED1status, LED2status));
}

void handle_led2on() {
  LED2status = HIGH;
  Serial.println("GPIO2 Status: ON");
  server.send(200, "text/html", SendHTML(LED1status, LED2status));
}

void handle_led2off() {
  LED2status = LOW;
  Serial.println("GPIO2 Status: OFF");
  server.send(200, "text/html", SendHTML(LED1status, LED2status));
}

void handle_NotFound() {
  server.send(404, "text/plain", "Not found");
}

String SendHTML(uint8_t led1stat, uint8_t led2stat) {
  String ptr = "<!DOCTYPE html> <html>\n";
  ptr += "<head><meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0, user-scalable=no\">\n";
  ptr += "<title>LED Control</title>\n";
  ptr += "<style>html { font-family: Helvetica; text-align: center;}\n";
  ptr += "body{margin-top: 50px;} h1 {color: #444444;margin: 50px auto 30px;} h3 {color: #444444;margin-bottom: 50px;}\n";
  ptr += ".button {display: block;width: 80px;background-color: #1abc9c;border: none;color: white;padding: 13px 30px;font-size: 25px;margin: 0px auto 35px;cursor: pointer;border-radius: 4px;}\n";
  ptr += ".button-on {background-color: #1abc9c;}\n";
  ptr += ".button-on:active {background-color: #16a085;}\n";
  ptr += ".button-off {background-color: #34495e;}\n";
  ptr += ".button-off:active {background-color: #2c3e50;}\n";
  ptr += "p {font-size: 14px;color: #888;margin-bottom: 10px;}\n";
  ptr += "</style>\n";
  ptr += "</head>\n";
  ptr += "<body>\n";
  ptr += "<h1>ESP8266 Serveur web</h1>\n";
  ptr += "<h3>Utilisation en point d'accès</h3>\n";
  
  if (led1stat)
    ptr += "<p>Etat LED1 : ON</p><a class=\"button button-off\" href=\"/led1off\">OFF</a>\n";
  else
    ptr += "<p>Etat LED1 : OFF</p><a class=\"button button-on\" href=\"/led1on\">ON</a>\n";

  if (led2stat)
    ptr += "<p>Etat LED2: ON</p><a class=\"button button-off\" href=\"/led2off\">OFF</a>\n";
  else
    ptr += "<p>Etat LED2: OFF</p><a class=\"button button-on\" href=\"/led2on\">ON</a>\n";
  
  ptr += "</body>\n";
  ptr += "</html>\n";
  
  return ptr;
}
