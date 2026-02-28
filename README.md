# leo_hid

Arduino Leonardo를 USB 게임패드(HID)로 동작시키고, 동시에 USB CDC 시리얼 명령으로 축/버튼 값을 제어하는 프로젝트입니다.

## 개요

- 보드: Arduino Leonardo
- 프레임워크: Arduino / PlatformIO
- HID 타입: Gamepad
- 입력 축: `x`, `y`, `z`, `rx`, `ry`
- 버튼: `b1` ~ `b4`
- 시리얼 속도: `115200`

이 프로젝트는 PC에서 시리얼 텍스트 명령을 보내면 Leonardo가 즉시 HID 상태를 갱신하도록 구성되어 있습니다.

## 빌드

```bash
pio run
```

## 업로드

```bash
pio run -t upload
```

Leonardo는 업로드 시점에 USB 포트가 잠깐 재할당됩니다. VS Code의 PlatformIO Serial Monitor가 열려 있으면 포트를 점유해서 업로드가 실패할 수 있습니다.

## 시리얼 명령 형식

한 줄에 하나의 명령을 보냅니다. 줄 끝에는 개행(`\n`)이 필요합니다.

예시:

```text
x 0.5
y -1.0
rx 1.0
b1 1
b1 0
about
reboot
```

## 지원 명령

### 축 명령

- `x <value>`
- `y <value>`
- `z <value>`
- `rx <value>`
- `ry <value>`

`value`는 `-1.0 ~ 1.0` 범위를 사용합니다. 내부적으로는 `-512 ~ 511` 범위의 HID 축 값으로 변환됩니다.

예:

```text
x 0.25
ry -0.8
```

응답 예:

```json
{"result":"ok","cmd":"x","val":0.25,"raw":127}
```

### 버튼 명령

- `b1 0|1`
- `b2 0|1`
- `b3 0|1`
- `b4 0|1`

예:

```text
b1 1
b1 0
```

응답 예:

```json
{"result":"ok","cmd":"b1","val":1}
```

### 기타 명령

- `about`
- `reboot`

`about` 응답 예:

```json
{"result":"ok","app":"leo_hid","version":"1.0.2"}
```

`reboot` 응답 예:

```json
{"result":"ok","cmd":"reboot"}
```

`reboot`는 watchdog reset을 사용해 보드를 재시작합니다.

## 부팅 시 동작

시리얼 포트가 열리면 아래 메시지를 한 번 출력합니다.

```text
:-]
leo_hid ready
```

또한 HID 상태는 20ms 주기로 keepalive 전송됩니다.

## 에러 응답

인자가 부족하거나 알 수 없는 명령이면 JSON 에러를 반환합니다.

예:

```json
{"result":"fail","ms":"need args"}
{"result":"fail","ms":"unknown command"}
{"result":"fail","ms":"line too long"}
```

## 테스트 팁

- Windows의 `joy.cpl` 게임 컨트롤러 설정 창은 포커스를 다시 줄 때 화면이 갱신돼 보일 수 있습니다.
- 실제 HID 입력 반영 여부는 브라우저 gamepad tester나 게임 내부 입력 화면에서 확인하는 편이 더 정확합니다.
- 시리얼 명령 전송 뒤 응답 JSON이 왔다면, 펌웨어 기준으로는 명령이 수신된 상태입니다.
