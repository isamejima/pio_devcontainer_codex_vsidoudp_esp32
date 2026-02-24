# 通信仕様

## 1. 通信インターフェース

- 上位入力1: USB Serial (`1,000,000 bps`)
- 上位入力2: UDP (`port 8888`, 固定IP `192.168.4.40`)

## 2. V-Sido パケット仕様

`At_Vsido_Connect_Library` で 1byte ずつ受信して解析します。

### 2.1 フレーム形式

| Byte | 意味 |
|---|---|
| 0 | `0xFF` (start) |
| 1 | OP（オペランド） |
| 2 | パケット長 `LN` |
| 3..(LN-2) | Data |
| LN-1 | XORチェックサム |

判定条件:

- `LN` は `4 <= LN < MAXPACKETLEN`
- `0..LN-1` の XOR が `0` であること

### 2.2 本実装で主に扱う OP

- `o`: 目標角度コマンド（Object）
- `t`: 目標トルクコマンド（Torque）
- `d`: データ要求/応答
- `c`: コンプライアンス設定
- `!`: ACK系

## 3. USB 処理ルール

- `USBSerial.available()` から 1byte ずつ読み込み
- `read1byte` 完了時のみ `unpackPacket` を実行
- 応答は `atvsdcon.r_str/r_ln` をそのまま USB に返送

## 4. UDP 処理ルール

- `udp.parsePacket()` で受信確認
- 受信 payload を 1byte ずつ `read1byte` へ投入
- パケット完成時に `unpackPacket`
- 応答は受信元 `IP/port` へ `udp.beginPacket` で返送

## 5. 現在の非対応範囲

- CAN(TWAI) フレームの送受信
- CAN 経由のサーボ制御（`A4`, `0x92` など）

