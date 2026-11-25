# ファームウェア開発ガイド

キーボードの組み立て全体については[ビルドガイド](../../buildguide_ja.md)、基板については[基板組立ガイド](../../board/README_ja.md)を参照してください。

本ディレクトリには、Gboard くるくる バージョン用に開発された **Seeed Studio XIAO ESP32C3**
向けキーボードファームウェアが収められています。

## 特徴

*   **ネイティブ BLE HID キーボード（NimBLE）**: ESP-IDF の NimBLE スタックを用いた BLE HID
    Peripheral 実装。パスキー認証（固定 Passkey: `600619`）および NVS へのボンディング保存（自動再接続）に対応しています。
*   **省電力設定の検証**: コイン電池駆動を目指して、`sdkconfig.defaults` による CPU 80MHz 化・SPI フラッシュ
    40MHz 化・Automatic Light Sleep（Tickless Idle）・Brownout Detector
    無効化や、最小送信出力（`-24 dBm`）などの設定を検証しました。
*   **USB Serial/JTAG ログ出力とテスト機能**: USB Type-C 接続（115200
    bps）でデバッグログを確認できるほか、ボード上の BOOT ボタン（GPIO9）でテスト用の `'a'` キー入力を送信できます。

## ディレクトリ構成

*   `platformio.ini` : PlatformIO 設定ファイル（ESP-IDF 環境、`seeed_xiao_esp32c3`）
*   `CMakeLists.txt` : ESP-IDF プロジェクト定義
*   `partitions.csv` : フラッシュパーティションテーブル（`nvs`, `phy_init`, `factory`）
*   `sdkconfig.defaults` : ESP-IDF のデフォルト設定（NimBLE、省電力、USB Serial/JTAG）
*   `src/` : ソースコード
    *   `main.c` : メイン処理（10ms ポーリングタスク、起動時ボンディング消去、BOOT ボタンテスト）
    *   `ble_hid.h` / `ble_hid.c` : NimBLE を用いた BLE HID Peripheral 実装
    *   `switches.h` / `switches.c` : 74HC166 シフトレジスタ制御（15個直列・120キー、ビットバンギング）
    *   `keymap.h` : 120キーのスイッチマトリクスと HID キーコードの対応テーブル

## 開発環境のセットアップ

開発には [Visual Studio Code](https://code.visualstudio.com/) と **PlatformIO IDE**
拡張機能を使用します。

1.  VS Code の拡張機能マーケットプレイスから **「PlatformIO IDE」** をインストールします。
2.  PlatformIO Home（画面下部の家のアイコン、または左サイドバーのアリのアイコン ＞ `PIO Home` ＞ `Open`）を開きます。
3.  左側メニューの **「Projects」** ＞ 右上の **「Add Existing」**
    をクリックし、本ディレクトリ（`esp32c3`）を選択して開きます。

## ビルドと書き込み方法

### 1. ファームウェアのビルド

VS Code 画面下部のステータスバーにある **チェックマーク（PlatformIO: Build）** をクリックするか、ターミナルで以下を実行します：

```bash
platformio run
```

### 2. ボードへの書き込みとログ確認

1.  XIAO ESP32C3 を USB ケーブルで PC に接続します。
2.  ステータスバーの **矢印マーク（PlatformIO: Upload）** をクリックするか、以下を実行します：

```bash
platformio run -t upload
```

シリアルログ（115200 bps）を確認する場合は、ステータスバーの **プラグアイコン（PlatformIO: Serial Monitor）**
または以下を実行します：

```bash
platformio device monitor
```

--------------------------------------------------------------------------------

## 設定のカスタマイズ

### Bluetooth 設定の変更 (`src/ble_hid.h`)

*   **デバイス名**: `BLE_DEVICE_NAME` でペアリング時に表示される名称を変更できます（デフォルト:
    `"Gboard Conveyorbelt"`）。
*   **パスキー番号**: `BLE_PASSKEY` でペアリング時に入力する 6 桁の PIN コードを変更できます（デフォルト: `600619`）。
*   **送信出力 (TX Power)**: `BLE_TX_POWER_LEVEL` で電波出力を調整できます（デフォルト:
    `ESP_PWR_LVL_N24` (-24 dBm)）。通信距離を伸ばしたい場合は `ESP_PWR_LVL_N12` や
    `ESP_PWR_LVL_N0` などに変更してください。
*   **アドバタイズ間隔**: `BLE_ADV_INTERVAL_MIN_MS` / `BLE_ADV_INTERVAL_MAX_MS`
    でアドバタイズ間隔を調整できます（デフォルト: `100` ms）。

### キーマッピングの変更 (`src/keymap.h`)

*   `keymap[]` 配列を編集することで、各物理スイッチに割り当てる HID キーコードや Shift
    修飾キーの有無（大文字・記号入力用）を変更できます。

### ハードウェアピン設定 (`src/switches.h`)

基板と XIAO ESP32C3 の接続ピンは以下のように割り当てられています：

*   **D0 (`GPIO2` / `PIN_74HC166_DATA`)**: 74HC166 のシリアルデータ出力 (Q7)
*   **D1 (`GPIO3` / `PIN_74HC166_SCLK`)**: シフトクロック
*   **D2 (`GPIO4` / `PIN_74HC166_SL`)**: シフト / ロード切り替え

--------------------------------------------------------------------------------

## トラブルシューティング

### ペアリング情報を初期化したい場合（ボンディング消去）

新しい PC やスマートフォンと再ペアリングする際、古いペアリング情報が残っていて接続に失敗する場合は、以下の手順で初期化できます：

1.  ボード上の **BOOT ボタン（GPIO9）** を押したまま電源を投入（またはリセット）します。
2.  起動時に NVS が消去され、保存されていた BLE ボンディング情報がすべて初期化されます。
3.  接続先デバイス側（PC やスマホ）の Bluetooth 設定画面からも、一度本キーボードを「登録解除（削除）」してから再ペアリングを行ってください。

### スイッチ未接続での動作確認

通常稼働中にボード上の **BOOT ボタン（GPIO9）** を押すと、スイッチ基板を接続していない状態でもテスト用として `'a'`
キー（`0x04`）が送信されます。
