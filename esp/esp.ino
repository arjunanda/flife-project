#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <DNSServer.h>

#include "config.h"
#include "handlers.h"

DNSServer        dnsServer;
ESP8266WebServer server(80);
bool             isLoggedIn = false;

void printBanner() {
  Serial.println();
  Serial.println(F("╔══════════════════════════════════════╗"));
  Serial.println(F("║         FLife Control System          ║"));
  Serial.println(F("║       AC Proyek Berkualitas            ║"));
  Serial.println(F("╚══════════════════════════════════════╝"));
  Serial.println();

  Serial.print(F("[CHIP]  ID       : 0x")); Serial.println(ESP.getChipId(), HEX);
  Serial.print(F("[CHIP]  Model    : ESP8266"));
  Serial.println();
  Serial.print(F("[CHIP]  CPU MHz  : ")); Serial.println(ESP.getCpuFreqMHz());
  Serial.print(F("[CHIP]  Flash    : ")); Serial.print(ESP.getFlashChipSize() / 1024); Serial.println(F(" KB"));
  Serial.print(F("[CHIP]  Free RAM : ")); Serial.print(ESP.getFreeHeap()); Serial.println(F(" bytes"));
  Serial.println();

  Serial.print(F("[WIFI]  SSID     : ")); Serial.println(F(AP_SSID));
  Serial.print(F("[WIFI]  Password : ")); Serial.println(F(AP_PASSWORD));
  Serial.print(F("[WIFI]  IP       : ")); Serial.println(WiFi.softAPIP());
  Serial.print(F("[WIFI]  Channel  : ")); Serial.println(WiFi.channel());
  Serial.println();

  Serial.println(F("[SYS]   HTTP server started on port 80"));
  Serial.println(F("[SYS]   DNS captive portal active"));
  Serial.println(F("[SYS]   Status: READY"));
  Serial.println(F("──────────────────────────────────────────"));
}

void setup() {
  Serial.begin(SERIAL_BAUD);
  delay(200);

  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASSWORD);
  dnsServer.start(53, "*", WiFi.softAPIP());

  server.on("/",          HTTP_GET,  handleRoot);
  server.on("/login",     HTTP_POST, handleLogin);
  server.on("/dashboard", HTTP_GET,  handleDashboard);
  server.on("/motor",  HTTP_GET, handleMotor);
  server.on("/logo",   HTTP_GET, handleLogo);
  server.on("/logout", HTTP_GET, handleLogout);
  server.onNotFound(handleNotFound);
  server.begin();

  printBanner();
}

void loop() {
  dnsServer.processNextRequest();
  server.handleClient();
}
