#pragma once

#include <ESP8266WebServer.h>

extern ESP8266WebServer server;
extern bool isLoggedIn;

void handleRoot();
void handleLogin();
void handleDashboard();
void handleMotor();
void handleLogo();
void handleLogout();
void handleNotFound();
