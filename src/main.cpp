#include <Arduino.h>
#include <Joystick.h>
#include "parseCmd.hpp"

Joystick_ Joystick(
    JOYSTICK_DEFAULT_REPORT_ID,
    JOYSTICK_TYPE_GAMEPAD,
    4,     // button count
    0,     // hat switch count
    true,  // X axis   (Left stick X)
    true,  // Y axis   (Left stick Y)
    true,  // Z axis   (추가 아날로그 X)
    true,  // Rx       (Right stick X)
    true,  // Ry       (Right stick Y)
    false, // Rz
    false, // rudder
    false, // throttle
    false, // accelerator
    false, // brake
    false  // steering
);

static bool g_serialAnnounced = false;
static bool g_lastSerialConnected = false;

bool isSerialConnected() {
    return (bool)Serial;
}

void printJsonLine(const __FlashStringHelper* message) {
    if (!isSerialConnected()) {
        return;
    }
    Serial.println(message);
}

void printReadyIfNeeded() {
    bool connected = isSerialConnected();
    if (!connected) {
        g_serialAnnounced = false;
        g_lastSerialConnected = false;
        return;
    }

    if (g_lastSerialConnected && g_serialAnnounced) {
        return;
    }

    Serial.println(F(":-]"));
    Serial.println(F("leo_hid ready"));
    g_serialAnnounced = true;
    g_lastSerialConnected = true;
}

void setup() {
    Serial.begin(115200);

    Joystick.setXAxisRange(-512, 511);
    Joystick.setYAxisRange(-512, 511);
    Joystick.setZAxisRange(-512, 511);
    Joystick.setRxAxisRange(-512, 511);
    Joystick.setRyAxisRange(-512, 511);
    Joystick.begin(false);
    Joystick.sendState();
}

void loop() {
    printReadyIfNeeded();

    static char lineBuf[64];
    static size_t lineLen = 0;

    while (Serial.available() > 0) {
        char ch = (char)Serial.read();

        if (ch == '\r') {
            continue;
        }

        if (ch == '\n') {
            if (lineLen > 0) {
                lineBuf[lineLen] = '\0';
                parseCmd(String(lineBuf));
                lineLen = 0;
            }
            continue;
        }

        if (lineLen < sizeof(lineBuf) - 1) {
            lineBuf[lineLen++] = ch;
        } else {
            lineLen = 0;
            printJsonLine(F("{\"result\":\"fail\",\"ms\":\"line too long\"}"));
        }
    }

    // HID keepalive: 20ms마다 상태 재전송
    static unsigned long lastSend = 0;
    if (millis() - lastSend >= 20) {
        Joystick.sendState();
        lastSend = millis();
    }
}
