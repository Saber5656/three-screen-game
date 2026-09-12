# MVP設計 · TV＋GamePad＋スマホ：秘密情報を分けた協力ゲーム

## 1. 問題と成功の定義

Wii Uの二画面に一般LAN接続のスマホを加え、個別の秘密情報を使うゲームを作る。二台目の無線GamePadをエミュレートする案ではない。

**ハードウェアMVP:** TVに共通盤面、GamePadに秘密の列、スマホに秘密の行。別々に選択・確定すると共同で正解マスを当てる。

**クラウド段階:** 4×4の協力パズル、権威サーバー、TV/GamePad/phone/adminの権限分離、秘密情報のサーバー側フィルタ、Web三画面、Wii UネイティブHTTPクライアント用ソース。

この二つを別の到達段階として管理する。シミュレーター、偽HTTPサーバー、合成画像での成功を実機の成功として報告しない。

## 2. アーキテクチャ

```text
PC / Node（秘密の正解・状態・権限）
 ├→ TV view: 公開盤面のみ
 ├→ 実Wii U native: TV公開盤面＋GamePadの列ヒント
 └→ スマホbrowser: 行ヒント＋行選択
phoneは通常LAN通信。GamePad専用無線プロトコルとは無関係。
```

## 3. 主な実装単位

`src/game.mjs`: 権威状態とビュー投影。`native/protocol.h`: 有界ASCIIパーサー。`native/main.c`: curlによるポーリング・2画面描画。`config.example.h`: 接続先とGamePad専用トークン。

## 4. データ／API境界

GET /api/sessionはadminのみ各roleトークンを得る。GET /api/stateは資格情報のroleに応じて秘密を除去。POST /api/action: choose/confirm/next＋seq。GET/POST /api/nativeはgamepadのみ、V1＋8整数の短いASCII状態。

スキーマの詳細は実コードとテストを最終的な契約とし、変更時には両方を更新する。外部SDKのcommitとヘッダーが異なる場合は推測で置換せず、取得版を記録して互換性を検証する。

## 5. MVPで含めないこと

- Wii U向けビルドとwiiu-curlリンク確認
- 実機TV/GamePad/スマホの同時起動
- 実機ネットワーク断・遅延・HOME復帰の検証

## 6. リスクと失敗の扱い

秘密をCSSで隠すだけでは不十分なのでAPIで分離している。ただし管理者/PCサーバー所有者に対する秘密保護はない。role URLは資格情報そのもの。nativeのHTTPは暗号化されないため不特定LANは禁止。

失敗を一般化しない。SDKコンパイル失敗／実機環境不備／アプリの欠陥／端末非対応／未実施を分けて記録する。ログやテストを削除してPASSにしない。秘密情報をマスクした再現手順を残す。

## 7. 拡張はMVP後

推理・脱出ゲームへ発展。スマホを複数参加者へ増やすならroom/参加者登録/失効を追加し、現MVPの固定3roleから再設計する。
