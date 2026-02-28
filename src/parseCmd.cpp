#include <Arduino.h>
#include <Joystick.h>
#include <avr/wdt.h>
#include "parseCmd.hpp"
#include "tonkey.hpp"

extern Joystick_ Joystick;

static tonkey g_parser;

static bool isSerialConnected() {
    return (bool)Serial;
}

static void printJsonLine(const __FlashStringHelper* message) {
    if (!isSerialConnected()) {
        return;
    }
    Serial.println(message);
}

static int toAxisValue(float value) {
    if (value < -1.0f) value = -1.0f;
    if (value > 1.0f) value = 1.0f;
    return (int)(value * 511.5f);
}

static void rebootBoard() {
    if (isSerialConnected()) {
        Serial.println(F("{\"result\":\"ok\",\"cmd\":\"reboot\"}"));
        Serial.flush();
    }

    delay(150);
    wdt_enable(WDTO_120MS);
    while (true) {
    }
}

void parseCmd(const String& line) {
    g_parser.parse(line);
    int tokenCount = g_parser.getTokenCount();

    if (tokenCount == 0) {
        return;
    }

    String cmd = g_parser.getToken(0);
    if (cmd == "about") {
        printJsonLine(F("{\"result\":\"ok\",\"app\":\"leo_hid\",\"version\":\"1.0.2\"}"));
        return;
    }

    if (cmd == "reboot") {
        rebootBoard();
        return;
    }

    if (tokenCount < 2) {
        printJsonLine(F("{\"result\":\"fail\",\"ms\":\"need args\"}"));
        return;
    }

    String val = g_parser.getToken(1);
    bool handled = true;
    bool axisCommand = true;
    int rawValue = toAxisValue(val.toFloat());

    if (cmd == "x") {
        Joystick.setXAxis(rawValue);
    }
    else if (cmd == "y") {
        Joystick.setYAxis(rawValue);
    }
    else if (cmd == "z") {
        Joystick.setZAxis(rawValue);
    }
    else if (cmd == "rx") {
        Joystick.setRxAxis(rawValue);
    }
    else if (cmd == "ry") {
        Joystick.setRyAxis(rawValue);
    }
    else if (cmd == "b1") {
        axisCommand = false;
        Joystick.setButton(0, val.toInt());
    }
    else if (cmd == "b2") {
        axisCommand = false;
        Joystick.setButton(1, val.toInt());
    }
    else if (cmd == "b3") {
        axisCommand = false;
        Joystick.setButton(2, val.toInt());
    }
    else if (cmd == "b4") {
        axisCommand = false;
        Joystick.setButton(3, val.toInt());
    }
    else {
        handled = false;
    }

    if (!handled) {
        printJsonLine(F("{\"result\":\"fail\",\"ms\":\"unknown command\"}"));
        return;
    }

    Joystick.sendState();

    if (!isSerialConnected()) {
        return;
    }

    Serial.print(F("{\"result\":\"ok\",\"cmd\":\""));
    Serial.print(cmd);
    Serial.print(F("\",\"val\":"));
    Serial.print(val);

    if (axisCommand) {
        Serial.print(F(",\"raw\":"));
        Serial.print(rawValue);
    }

    Serial.println(F("}"));
}
