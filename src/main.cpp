#include <M5Unified.h>
#include <FastLED.h>
#include <At_Vsido_Connect_Library.h>
#include <SPI.h>
#include <Ethernet.h>
#include <EthernetUdp.h>

constexpr uint32_t SERIAL_BAUD = 1000000;
constexpr uint8_t NUM_MOTORS = 20;

constexpr uint8_t LED_PIN = 35;
constexpr uint8_t LED_COUNT = 1;
CRGB led;

At_Vsido_Connect_Library atvsdcon = At_Vsido_Connect_Library();

const int localPort = 8888;
const IPAddress ip(192, 168, 4, 40);
EthernetUDP udp;
byte mac[] = {0xDE, 0xAD, 0xBE, 0xEF, 0xFE, 0xED};

constexpr int PIN_SCK = 5;
constexpr int PIN_MISO = 7;
constexpr int PIN_MOSI = 8;
constexpr int PIN_CS = 6;

void setLed(const CRGB &color) {
  led = color;
  FastLED.show();
}

void VSD_isrRx() {
  while (USBSerial.available()) {
    const unsigned char ch = USBSerial.read();
    if (!atvsdcon.read1byte(ch)) {
      continue;
    }
    if (!atvsdcon.unpackPacket()) {
      continue;
    }
    USBSerial.write(atvsdcon.r_str, atvsdcon.r_ln);
  }
}

void VSD_isrUDP() {
  const int packetSize = udp.parsePacket();
  if (packetSize <= 0) {
    return;
  }

  const IPAddress remoteIp = udp.remoteIP();
  const int remotePort = udp.remotePort();

  char packetBuffer[255];
  const int readLen = (packetSize < static_cast<int>(sizeof(packetBuffer)))
                          ? packetSize
                          : static_cast<int>(sizeof(packetBuffer));
  udp.read(packetBuffer, readLen);

  for (int i = 0; i < readLen; ++i) {
    const unsigned char ch = static_cast<unsigned char>(packetBuffer[i]);
    if (!atvsdcon.read1byte(ch)) {
      continue;
    }
    if (!atvsdcon.unpackPacket()) {
      continue;
    }

    udp.beginPacket(remoteIp, remotePort);
    udp.write(atvsdcon.r_str, atvsdcon.r_ln);
    udp.endPacket();
  }
}

void setup_ethudp() {
  SPI.begin(PIN_SCK, PIN_MISO, PIN_MOSI, -1);
  Ethernet.init(PIN_CS);
  Ethernet.begin(mac, ip);
  udp.begin(localPort);
}

void setup() {
  auto cfg = M5.config();
  M5.begin(cfg);

  FastLED.addLeds<WS2812, LED_PIN, GRB>(&led, LED_COUNT);
  FastLED.setBrightness(128);
  setLed(CRGB::Red);

  USBSerial.begin(SERIAL_BAUD);
  delay(5000);

  setup_ethudp();
  USBSerial.println("[setup] Ethernet and UDP initialized");
  USBSerial.printf("[setup] IP: %s\n", Ethernet.localIP().toString().c_str());

  // サーボの接続状態を初期化
  for (uint8_t id = 1; id <= NUM_MOTORS; ++id) {
    atvsdcon.servo_connected[id] = true;
  }

  setLed(CRGB::Blue);
}

void loop() {
  // V-Sido Packet 受信処理
  VSD_isrRx();
  VSD_isrUDP();

  // ここでサーボの駆動処理を行う
  for (uint8_t id = 1; id <= NUM_MOTORS; ++id) {
    if(!atvsdcon.servo_connected[id]) {
      continue;  // サーボが接続されていない場合はスキップ
    }
    float target_angle=atvsdcon.servo_angles[id]*0.1;
    float target_torque=atvsdcon.servo_torques[id]*0.1;

    // ここで実際のサーボ制御コードを呼び出す
    // 例: setServoAngle(id, target_angle);
    // 例: setServoTorque(id, target_torque);    
  }

  // ここでサーボの現在値を更新する処理を行う
  for (uint8_t id = 1; id <= NUM_MOTORS; ++id) {
    if(!atvsdcon.servo_connected[id]) {
      continue;  // サーボが接続されていない場合はスキップ
    }
    // ここで実際のサーボから現在値を取得するコードを呼び出す
    // 例: atvsdcon.servo_present_angles[id] = getServoCurrentAngle(id)*10;
    // 例: atvsdcon.servo_present_torques[id] = getServoCurrentTorque(id)*10;
  }
  
  // ループの最後に少し待機して、CPU使用率を抑える
  delay(1);//必要に応じて調整。
}

