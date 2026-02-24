# pio_vsidoudp_esp32

## ドキュメント

- 仕様・開発ガイドは [docs/README.md](./docs/README.md) を参照してください。

## Dev Container (PlatformIO)

このリポジトリには PlatformIO 開発用の Dev Container 設定を追加しています。

1. VS Code でこのフォルダを開く
2. `Dev Containers: Reopen in Container` を実行
3. コンテナ内で `pio run` / `pio run -t upload` / `pio device monitor` を実行

### メモ

- PlatformIO コアは Docker volume (`platformio-core-cache`) に保存されるため、再作成時の再ダウンロードを抑えられます。
- ESP32 への USB 書き込みをコンテナ内で行う場合は、ホスト側の Docker/Dev Containers 設定で USB デバイスアクセスを許可してください（環境依存）。

### VS Code 拡張の運用

- ホスト側（コンテナを開く前）で必要な拡張は `.vscode/extensions.json` で管理しています。
- コンテナ内で必要な拡張（`platformio.platformio-ide` など）は `.devcontainer/devcontainer.json` の `customizations.vscode.extensions` で管理しています。

### Git 運用ルール

- 開発（ビルド、書き込み、シリアルモニタ、デバッグ）は Dev Container 内で実施します。
- `git add` / `git commit` / `git push` はホスト側ターミナルで実施します。
- 1つの変更セット内で、Git 操作環境（ホスト/コンテナ）を混在させない運用にします。
