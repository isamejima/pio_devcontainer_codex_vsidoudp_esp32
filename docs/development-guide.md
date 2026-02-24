# 開発ガイド

## 1. ビルド環境

### 1.1 PlatformIO 設定

- environment: `[env:m5stack-atoms3]`
- board: `m5stack-atoms3`
- framework: `arduino`
- platform: `espressif32@6.10.0`

依存ライブラリ:

- `m5stack/M5Unified@^0.2.7`
- `adafruit/Adafruit NeoPixel@^1.15.1`
- `fastled/FastLED@^3.9.19`
- `arduino-libraries/Ethernet@^2.0.2`

## 2. Dev Container

### 2.1 ベース構成

- image: `mcr.microsoft.com/devcontainers/base:ubuntu-22.04`
- PlatformIO CLI は `pip` で導入
- `PLATFORMIO_CORE_DIR=/home/vscode/.platformio`
- `platformio-core-cache` volume をマウント

### 2.2 コンテナ内 VS Code 拡張

必須拡張:

- `platformio.platformio-ide`
- `openai.chatgpt`

補助拡張:

- `ms-vscode.cpptools`
- `ms-vscode.vscode-serial-monitor`
- `marus25.cortex-debug` はコメントアウトで保持（ARM Cortex 向け）

## 3. 典型的な開発手順

1. VS Code でリポジトリを開く
2. `Dev Containers: Rebuild and Reopen in Container`
3. コンテナ内ターミナルで `pio run`
4. 必要に応じて `pio run -t upload`
5. 必要に応じて `pio device monitor`

## 4. Git運用ルール

- 開発作業（ビルド/書き込み/モニタ/デバッグ）は Dev Container 内
- Git操作（`git add`, `git commit`, `git push`）はホスト側ターミナル
- 同一変更セットでホスト/コンテナの Git 操作を混在させない

## 5. よくある注意点

- 初回ビルド時は PlatformIO 依存のダウンロードで時間がかかる

### 5.1 USB 書き込みをコンテナ内で行う場合（Windows + WSL2）

USB デバイスは自動でコンテナへ渡らないため、以下の手順でホスト側設定が必要です。

1. 管理者 PowerShell で USB デバイスを確認

```powershell
usbipd list
```

2. 初回のみ共有化（管理者）

```powershell
usbipd bind --busid <BUSID>
```

3. WSL へアタッチ

```powershell
usbipd attach --wsl --busid <BUSID>
```

4. WSL 側でシリアルデバイス名を確認

```bash
ls -l /dev/ttyUSB* /dev/ttyACM*
```

5. `.devcontainer/devcontainer.json` の `runArgs` で対象デバイスを有効化

- `--device=/dev/ttyUSB0:/dev/ttyUSB0` または `--device=/dev/ttyACM0:/dev/ttyACM0`
- 必要に応じて `--group-add=dialout`

6. `Dev Containers: Rebuild and Reopen in Container` を実行

7. コンテナ内で確認

```bash
pio device list
```

### 5.2 補足

- 書き込みポートを固定したい場合は `platformio.ini` に `upload_port = /dev/ttyUSB0` のように設定します。
- セキュリティ上、`--privileged` は極力使わず、`--device` 指定を推奨します。
