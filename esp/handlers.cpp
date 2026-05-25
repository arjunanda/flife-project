#include "handlers.h"
#include "config.h"
#include "logo.h"
#include "pages.h"

static String clientIP() {
  return server.client().remoteIP().toString();
}

// log() disabled saat WITH_MEGA — Serial dipakai untuk komunikasi Mega
static void log(const String& msg) {
#ifndef WITH_MEGA
  Serial.println("[" + clientIP() + "] " + msg);
#endif
}

static bool requireLogin() {
  if (!isLoggedIn) {
    log("401 -> redirect /");
    server.sendHeader("Location", "/");
    server.send(302, "text/plain", "");
    return false;
  }
  return true;
}

void handleRoot() {
  server.sendHeader("Cache-Control", "no-cache, no-store, must-revalidate");
  if (isLoggedIn) {
    log("GET / -> redirect /dashboard");
    server.sendHeader("Location", "/dashboard");
    server.send(302, "text/plain", "");
    return;
  }
  log("GET /");
  String page = FPSTR(LOGIN_PAGE);
  page.replace("%ERROR%", "");
  server.send(200, "text/html", page);
}

void handleLogin() {
  String user = server.arg("user");
  String pass = server.arg("pass");

  if (user == LOGIN_USER && pass == LOGIN_PASS) {
    isLoggedIn = true;
    log("POST /login OK user=" + user);
    server.sendHeader("Location", "/dashboard");
    server.send(302, "text/plain", "");
  } else {
    log("POST /login FAIL user=" + user);
    String page = FPSTR(LOGIN_PAGE);
    page.replace("%ERROR%", "<p class='err'>Username atau password salah</p>");
    server.send(200, "text/html", page);
  }
}

void handleDashboard() {
  if (!requireLogin()) return;
  log("GET /dashboard");
  server.sendHeader("Cache-Control", "no-cache, no-store, must-revalidate");
  String page = FPSTR(DASHBOARD_PAGE);
  page.replace("%MAX_STEP%",  String(MAX_MOVE_STEP));
  page.replace("%MAX_SPEED%", String(MAX_SPEED));
  server.send(200, "text/html", page);
}

void handleMotor() {
  if (!requireLogin()) return;

  int    motorNum = server.arg("m").toInt();
  String dir      = server.arg("dir");
  int    steps    = server.arg("steps").toInt();
  int    speed    = server.arg("speed").toInt();

  if (motorNum < 1 || motorNum > MOTOR_COUNT ||
      (dir != "fwd" && dir != "bwd" && dir != "stop") ||
      steps < 1 || steps > MAX_MOVE_STEP ||
      speed < 1 || speed > MAX_SPEED) {
    log("GET /motor 400 bad params");
    server.send(400, "text/plain", "Bad request");
    return;
  }

  log("GET /motor m=" + String(motorNum) + " dir=" + dir +
      " steps=" + String(steps) + " speed=" + String(speed));

#ifdef WITH_MEGA
  String cmd = "M" + String(motorNum) + ":" + dir + ":" + String(steps) + ":" + String(speed);
  Serial.println(cmd);

  String resp = "";
  unsigned long t = millis();
  while (millis() - t < 2000) {
    if (Serial.available()) {
      resp = Serial.readStringUntil('\n');
      resp.trim();
      break;
    }
    yield();
  }

  if (resp.isEmpty()) resp = "Motor " + String(motorNum) + ": no response from Mega";
  log("Mega: " + resp);
  server.send(200, "text/plain", resp);
#else
  server.send(200, "text/plain",
    "Motor " + String(motorNum) + " -> " + dir +
    " | steps:" + String(steps) + " speed:" + String(speed));
#endif
}

void handleLogo() {
  server.sendHeader("Cache-Control", "max-age=86400");
  server.send_P(200, PSTR("image/png"), (const char*)LOGO_PNG, LOGO_PNG_LEN);
}

void handleLogout() {
  log("GET /logout");
  isLoggedIn = false;
  server.sendHeader("Location", "/");
  server.send(302, "text/plain", "");
}

void handleNotFound() {
  log("404 " + server.uri() + " -> redirect /");
  server.sendHeader("Location", "http://192.168.4.1/");
  server.send(302, "text/plain", "");
}
