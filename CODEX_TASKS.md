# Codexへの実装・調整指示 · TV＋GamePad＋スマホ：秘密情報を分けた協力ゲーム

## 作業契約

目的はTVに共通盤面、GamePadに秘密の列、スマホに秘密の行。別々に選択・確定すると共同で正解マスを当てる。

最初に既存の実装とテストを実行し、既知の合格範囲を壊さない。全面再生成から始めない。ハード操作前に現在のOS・機器・ファーム・復旧手段を確認する。外部依存は`SOURCES.md`から一次資料を確認し、導入版/commitを記録してから使用する。

## 1. ブラウザ3台相当で遊ぶ

npm test→npm start。admin画面で生成されたTV/GamePad/phoneの各URLを別ブラウザ/ページへ配布。GamePadは列だけ、phoneは行だけ、TVは両方を持たないことをネットワーク応答でも確認する。

**完了時の出力:** 実行コマンド、変更差分、期待値、実結果、未解決事項を`LOCAL_RESULTS.md`に追記する。対象が未接続ならNOT_RUNと記録して次のハード段階へ進まない。

## 2. LANへ限定公開する

信頼LANだけにHOSTとランダムLAB_TOKENを設定。各人へadminではなく専用role URLを渡す。native/config.hにはGamePadトークンだけを設定しGitへ含めない。

**完了時の出力:** 実行コマンド、変更差分、期待値、実結果、未解決事項を`LOCAL_RESULTS.md`に追記する。対象が未接続ならNOT_RUNと記録して次のハード段階へ進まない。

## 3. 05の実機成功を再利用

05の二画面表示が動いてから本nativeをビルド。まずGET /api/nativeを取ってパースできることだけを表示、その後TV/DRCとタッチ/Aボタンをつなぐ。

**完了時の出力:** 実行コマンド、変更差分、期待値、実結果、未解決事項を`LOCAL_RESULTS.md`に追記する。対象が未接続ならNOT_RUNと記録して次のハード段階へ進まない。

## 4. 切断を見える化する

PCサーバー停止、401、タイムアウト、重複seqを試す。MVPは最大400msの同期curlなので描画が止まる可能性がある。実測して必要なら通信をワーカースレッドへ移す。

**完了時の出力:** 実行コマンド、変更差分、期待値、実結果、未解決事項を`LOCAL_RESULTS.md`に追記する。対象が未接続ならNOT_RUNと記録して次のハード段階へ進まない。

## 5. ゲームとして検証する

TVを共通情報に限定したまま双方が選択・確定→正解/不正解→admin次ラウンドを10回。スクリーンショットだけでなく各roleのAPI応答も証跡に残す。

**完了時の出力:** 実行コマンド、変更差分、期待値、実結果、未解決事項を`LOCAL_RESULTS.md`に追記する。対象が未接続ならNOT_RUNと記録して次のハード段階へ進まない。

## ターゲットビルドの入口

次はSDK導入済みのPOSIX系シェルの例。`DEVKITPRO`を勝手に設定し直さず、実在するインストールを確認する。Windowsでは導入方法に応じたdevkitProのシェルを用いる。

```sh
# 06のみ: native/config.example.hをnative/config.hへコピーし、手元の値を設定する
"$DEVKITPRO/portlibs/wiiu/bin/powerpc-eabi-cmake" -S native -B build/wiiu
cmake --build build/wiiu --parallel
```

このコマンドはクラウドでは未実行。SDKに含まれる公式Hello Worldを先に同じ環境で通すこと。`.rpx/.wuhb`の生成・SDへのコピー・起動はそれぞれ別の確認項目。06はwiiu-curl/pkg-configのターゲット側解決も確認する。ホスト側libcurlを誤リンクしない。

## ブラウザE2Eを再実行する

`tools/browser_smoke.py`はPython版Playwright用の追加検証スクリプト。ランタイム依存ではない。既に利用可能なブラウザがあれば`BROWSER_EXECUTABLE`に絶対パスを設定して使う。Playwright/ブラウザの導入が必要なら人間に確認してから行う。管理ポリシーによるブロックをフラグやプロキシで迂回しない。

```sh
python tools/browser_smoke.py
```

テスト用ポートでこのプロジェクトのサーバーを起動する。普段起動中の同じポートを止めてから実行する。結果は`verification/local-browser-smoke.json`。合成映像の成功も実機成功とは別。

## 依頼文（このプロジェクトを開いたCodexへ）

```text
AGENTS.md、README.md、MVP_DESIGN.md、CODEX_TASKS.md、STATUS.mdを読んでください。
最初にテストを再実行し、変更せずにベースライン結果を報告してください。
その後、CODEX_TASKS.mdの順にこのプロジェクトだけを実機MVPへ進めてください。
ローカル環境から安全に確認できる情報は読み取りで調べ、不足する機種/OS/接続情報だけ私に確認してください。
SDK/OS/ドライバーのインストール、本体やSDの書込み、ネットワークの変更は、対象と復旧方法を示して承認を得てください。
クラウドの合格、ブラウザの合格、ターゲットビルド、実機成功を混同しないでください。
変更ごとにテストし、LOCAL_RESULTS.mdとSTATUS.mdを根拠付きで更新してください。
```
