# AGENTS.md

## 1. Scope
- 本ファイルは、このリポジトリで作業する Codex/Claude Code 系エージェント向けの共通ルール。
- 目的は「短い指示で再現性高く、安全に変更を完了する」こと。
- 追加の `AGENTS.md` がサブディレクトリに存在する場合は、より深い階層を優先する。

## 2. Priorities
- 優先順は「ユーザー指示 > システム/開発者指示 > 本ファイル > 既存コード慣習」。
- 不明点は推測で広げず、影響範囲を最小化して進める。
- 無関係な変更、全面リファクタ、フォーマットだけの差分は避ける。

## 3. Project Context
- PlatformIO environment: `[env:m5stack-atoms3]`
- Platform: `espressif32@6.10.0`
- Framework: `arduino`
- Board: `m5stack-atoms3`
- 主要設定ファイル: `platformio.ini`, `docs/development-guide.md`

## 4. Standard Workflow
- 1) 変更対象の把握: 関連ファイルを読み、既存実装に合わせる。
- 2) 変更計画: 小さなステップで実装方針を固定する。
- 3) 実装: 目的達成に必要な最小差分のみを適用する。
- 4) 検証: 可能な範囲でビルド/テスト/静的確認を実行する。
- 5) 報告: 変更点、理由、未実施検証、次の推奨アクションを簡潔に示す。

## 5. Commands
- Build: `pio run`
- Upload: `pio run -t upload`
- Monitor: `pio device monitor`

## 6. Coding Rules
- 既存の命名・構造・コメントスタイルを維持する。
- 依存追加が必要な場合は `platformio.ini` の `lib_deps` を更新する。
- ビルド設定を更新した場合は `docs/development-guide.md` も同期する。
- 日本語ドキュメントは簡潔で実行可能な表現を優先する。

## 7. Validation Rules
- コード変更後は、可能なら `pio run` を実行して成功を確認する。
- 実機依存の検証は、実行可否を明記する。
- 実行できない検証は「未実施理由」と「実施コマンド」を必ず残す。

## 8. Multi-Agent Policy (Enabled)
- 本リポジトリではマルチエージェント作業を許可する。
- 推奨分担は `Research` / `Implement` / `Review` の機能分離。
- 各エージェントは担当範囲を限定し、受け渡し時に以下を共有する。
- 共有必須項目: 目的、対象ファイル、前提、未解決事項、検証結果。
- 最終統合担当は 1 エージェントに固定し、重複編集競合を解消してから報告する。
- 高リスク変更（設定、ビルド基盤、依存更新）はレビュー担当の確認を必須とする。

## 9. Response Contract
- 変更報告は「何を変更したか」「なぜ必要か」を先に示す。
- ファイルパスを明記し、必要なら実行コマンドを添える。
- 失敗や制約は隠さず、代替案を 1 つ以上提示する。
