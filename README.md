# Practice-Qt

온디바이스AI SW개발 과정의 **Qt 6 GUI 실습 코드**입니다. (2026.11)

Raspberry Pi에서 돌아가는 IoT 클라이언트 앱을 탭 하나씩 늘려 가며 만들었습니다. 디바이스 드라이버(`/dev/ledkey_dev`), TCP 소켓 서버, SQLite, 웹캠 스트림, OpenCV를 한 화면에 묶는 것이 목표였습니다.

- 환경: Qt 6.8 (Qt Creator), VirtualBox Ubuntu → Raspberry Pi 4
- 모듈: `widgets`, `network`, `charts`, `sql`, `webenginewidgets`, OpenCV
- 연결 대상: [Practice-RPi-BSP](https://github.com/rapagoo/Practice-RPi-BSP)의 ledkey 드라이버, [Practice-Linux](https://github.com/rapagoo/Practice-Linux)의 IoT 소켓 서버, mjpg-streamer

> KCCI 수업 실습을 따라 작성한 코드가 바탕입니다. Qt 교재 예제 원본은 넣지 않았고, 강사 배포본은 비교용으로 `reference/`에 따로 두었습니다.

## 실습 목록

| 폴더 | 내용 | 핵심 개념 |
|---|---|---|
| [01_widgets](01_widgets) | 첫 위젯, 버튼 | 시그널·슬롯, `.ui` 폼 |
| [02_webcam](02_webcam) | mjpg-streamer 화면 보기, OpenCV 첫 예제와 카메라 캡처 | `QWebEngineView`, `cv::VideoCapture` |
| [03_AiotQtClient](03_AiotQtClient) | 7개 탭으로 된 IoT 클라이언트 (아래 표) | `QTabWidget`, 탭마다 클래스 분리 |
| [04_SensorManHSR](04_SensorManHSR) | 센서 데이터만 다루도록 직접 다시 구성한 앱: 소켓 수신 → 차트 → DB | 같은 구조를 처음부터 다시 짜 보기 |

### 03_AiotQtClient 탭 구성

탭 하나를 추가할 때마다 커밋을 남겼습니다. 커밋 기록을 따라가면 앱이 커지는 순서대로 볼 수 있습니다.

| 탭 | 기능 | 파일 |
|---|---|---|
| 1 기기 제어 | 드라이버 파일을 열어 LED 쓰기, key 입력을 `QSocketNotifier`로 받기 | `keyled.cpp`, `tab1devicecontrol.cpp` |
| 2 소켓 클라이언트 | `[ID:PW]`로 서버 로그인, 메시지 송수신, 터치용 가상 키보드 | `socketclient.cpp`, `keyboard.cpp` |
| 3 컨트롤 패널 | 조명·플러그 버튼 → 소켓 명령, 상태에 따라 아이콘 바꾸기 | `tab3controlpannel.cpp` |
| 4 센서 차트 | `@`로 구분된 `ID@SENSOR@조도@온도@습도` 메시지를 파싱해 실시간 선 그래프 | `tab4sensorchart.cpp` |
| 5 센서 DB | SQLite(`aiot.db`)에 저장하고 기간으로 조회 | `tab5sensordatabase.cpp` |
| 6 웹카메라 | mjpg-streamer 스트림을 `QWebEngineView`로 표시 | `tab6webcamera.cpp` |
| 7 OpenCV | 카메라 프레임을 스레드에서 받아 `QImage`로 표시 | `tab7camopencv.cpp`, `webcamthread.cpp` |

### reference: 강사 제공 코드

| 폴더 | 내용 |
|---|---|
| [reference/AiotQtClient_prof](reference/AiotQtClient_prof) | 탭 1~3(기기 제어, 소켓 클라이언트, 컨트롤 패널)까지의 강사 버전. `03_AiotQtClient`의 탭 3 커밋과 비교해 볼 수 있습니다 |

## 빌드

```bash
cd 03_AiotQtClient
qmake6 && make        # 또는 Qt Creator에서 .pro 열기
```

서버 주소와 포트는 `socketclient.h`, 웹캠 주소는 `tab6webcamera.cpp`에 있습니다. 실습 환경 값이라 바꿔서 써야 합니다.

## 배운 점

- **기능을 탭 단위 클래스로 나누니** 탭이 7개가 되어도 `mainwidget.cpp`는 탭을 만들고 시그널을 이어 주는 일만 남았습니다. 소켓 수신 → 차트·DB 갱신처럼 탭끼리 데이터가 오가는 부분은 시그널·슬롯으로 연결했습니다.
- **드라이버도 그냥 파일이다:** `/dev/ledkey_dev`를 `QFile`로 열고, key 입력은 `QSocketNotifier`로 감시하면서 GUI 이벤트 루프를 막지 않고 읽었습니다.
- **오래 걸리는 일은 스레드로 뺐다:** OpenCV 프레임 캡처를 GUI 스레드에서 돌리면 화면이 멈춰서 `QThread`로 옮기고 프레임만 시그널로 넘겼습니다.
- **같은 구조를 처음부터 다시 짜 보며(`SensorManHSR`)** 소켓 → 파싱 → 차트 → DB 흐름을 따라 치는 것이 아니라 스스로 설계할 수 있는지 확인했습니다.
