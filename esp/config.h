#pragma once

#define AP_SSID     "FLife-WiFi"
#define AP_PASSWORD "12345678"
#define LOGIN_USER  "admin"
#define LOGIN_PASS  "admin123"

#define SERIAL_BAUD   115200
#define MOTOR_COUNT   3
#define MAX_MOTOR_POS 2000   // harus sama dengan Mega
#define MAX_MOVE_STEP 500    // default max step sekali gerak
#define MAX_SPEED     1000   // default max speed (steps/s)

// Uncomment saat Mega sudah tersambung via Serial
// #define WITH_MEGA
