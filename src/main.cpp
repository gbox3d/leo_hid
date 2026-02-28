#include <Arduino.h>
#include <Joystick.h>
#include <math.h>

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

void setup() {
    Joystick.setXAxisRange(-512, 511);
    Joystick.setYAxisRange(-512, 511);
    Joystick.setZAxisRange(-512, 511);
    Joystick.setRxAxisRange(-512, 511);
    Joystick.setRyAxisRange(-512, 511);
    Joystick.begin(false);
}

void loop() {
    unsigned long ms = millis();

    // Left stick: 3초 주기 원운동
    float phaseL = (ms % 3000) / 3000.0 * 2.0 * M_PI;
    Joystick.setXAxis((int)(sin(phaseL) * 511.5));
    Joystick.setYAxis((int)(cos(phaseL) * 511.5));

    // Z axis: 4초 주기 좌우 왕복
    float phaseZ = (ms % 4000) / 4000.0 * 2.0 * M_PI;
    Joystick.setZAxis((int)(sin(phaseZ) * 511.5));

    // Buttons: 1초 주기로 버튼 0~3 순차 push & release
    // 4초 전체 사이클, 각 버튼이 1초씩 눌림
    int btnSlot = (ms / 1000) % 4;
    // 각 1초 구간의 전반 500ms push, 후반 500ms release
    bool btnPressed = (ms % 1000) < 500;
    for (int i = 0; i < 4; i++) {
        Joystick.setButton(i, (i == btnSlot) && btnPressed);
    }

    // Right stick: 5초 주기 원운동 (구분을 위해 다른 주기)
    float phaseR = (ms % 5000) / 5000.0 * 2.0 * M_PI;
    Joystick.setRxAxis((int)(sin(phaseR) * 511.5));
    Joystick.setRyAxis((int)(cos(phaseR) * 511.5));

    Joystick.sendState();
    delay(10);
}
