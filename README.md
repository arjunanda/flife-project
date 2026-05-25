# FLife Project

Motor control system — ESP8266 web interface + Arduino Mega stepper controller.

## Structure

```
esp/    — ESP8266 captive portal & web dashboard (upload to ESP8266)
mega/   — Arduino Mega motor controller via RAMPS 1.4 (upload to Mega)
```

## Communication

ESP8266 → Mega (Serial): `M<n>:<dir>:<steps>:<speed>`  
Mega → ESP8266: `M<n>:OK:<pos>/<max>`

## Hardware

- ESP8266 — WiFi AP, web dashboard, login portal
- Arduino Mega + RAMPS 1.4 — 3x stepper motor (X/Y/Z), A4988 drivers
