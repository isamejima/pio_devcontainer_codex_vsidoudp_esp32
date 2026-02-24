# システム仕様

## 1. 目的

本ファームウェアは、上位から受ける V-Sido コマンド（USB Serial または UDP）を解釈し、  
`At_Vsido_Connect_Library` による応答パケットを返す通信ノードです。

## 2. 対象環境

### 2.1 ハードウェア前提

- ボード: `m5stack-atoms3`
- Ether(SPI) ピン: `SCK=5`, `MISO=7`, `MOSI=8`, `CS=6`
- LED: `GPIO35`（FastLED / WS2812）

### 2.2 ソフトウェア前提

- Framework: Arduino
- PlatformIO 環境: `[env:m5stack-atoms3]`
- platform: `espressif32@6.10.0`
- monitor_speed: `1000000`
- upload_speed: `921600`

## 3. 固定パラメータ

- USB シリアルボーレート: `1,000,000`
- UDP 受信ポート: `8888`
- 固定 IP: `192.168.4.40`
- MAC: `DE:AD:BE:EF:FE:ED`
- 管理対象サーボ ID 範囲: `1..20`

## 4. 起動シーケンス

1. M5 初期化
2. FastLED 初期化、LED を赤へ設定
3. USB Serial 開始（`1Mbps`）
4. 5秒待機
5. Ethernet/UDP 初期化
6. `servo_connected[1..20]` を `false` に初期化
7. LED を青へ変更して通常ループへ遷移

## 5. 通常ループ仕様

ループでは次を毎回処理します。

1. USB Serial 受信 (`VSD_isrRx`)
2. UDP 受信 (`VSD_isrUDP`)

両ハンドラとも、受信したバイト列を `At_Vsido_Connect_Library::read1byte` に投入し、  
パケット完成時に `unpackPacket` を呼び出して返信データ `r_str/r_ln` を返送します。

## 6. 実装上の制約

- UDP は固定IP・固定ポート前提です（DHCP 非対応）