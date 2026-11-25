# ファームウェア開発ガイド

キーボードの組み立て全体については[ビルドガイド](../buildguide_ja.md)、基板については[基板組立ガイド](../board/README_ja.md)を参照してください。

本ディレクトリには、Gboard くるくる バージョンの開発過程で使用・検証した複数のマイコン向けファームウェアを収めています。開発当初は WCH CH559
での実装を進めましたが基板・実装サイズの制約から断念し、続いて Seeed Studio XIAO ESP32C3
でも検証を行いましたが消費電力の課題により採用を見送りました。最終的に、小型かつ超低消費電力でコイン電池駆動に対応できる **Seeed Studio XIAO
nRF52840（XIAO BLE）** 向けファームウェアを採用版としています。

## ビルド済みファームウェア (`prebuilt/`)

採用版である XIAO nRF52840 用のビルド済みファームウェアは [`prebuilt/`](./prebuilt/)
以下に配置しています。キーマップや Bluetooth 設定のカスタマイズが不要な場合は、ビルド環境を構築せずにそのまま書き込んで利用できます。

-   [`prebuilt/nrf52840.uf2`](./prebuilt/nrf52840.uf2) :
    ブートローダーモード（ボード側面のリセットボタンを素早く 2 回押し）でマウントされる `XIAO-BOOT`
    ドライブにドラッグ＆ドロップして書き込める UF2 イメージ
-   [`prebuilt/nrf52840.hex`](./prebuilt/nrf52840.hex) : Intel HEX
    形式のファームウェアバイナリ

書き込み手順やペアリング方法の詳細は [`nrf52840/README_ja.md`](./nrf52840/README_ja.md) を参照してください。

## ファームウェア一覧

それぞれの開発環境・ビルド方法・カスタマイズ手順などの詳細は、各ディレクトリ以下の `README_ja.md` を参照してください。

-   [**`nrf52840/`**（採用版）](./nrf52840/README_ja.md)
    -   **Seeed Studio XIAO nRF52840（XIAO BLE）** 向けの BLE HID
        キーボードファームウェア（PlatformIO / Adafruit Bluefruit）。超低消費電力アーキテクチャにより CR1220
        などの小型コイン電池で安定稼働する最終採用版です。詳しくは
        [`nrf52840/README_ja.md`](./nrf52840/README_ja.md) を参照してください。
-   [**`esp32c3/`**（試作・不採用）](./esp32c3/README_ja.md)
    -   **Seeed Studio XIAO ESP32C3** 向けの BLE HID キーボードファームウェア（PlatformIO /
        ESP-IDF）。消費電力の課題により採用を見送りました。詳しくは
        [`esp32c3/README_ja.md`](./esp32c3/README_ja.md) を参照してください。
-   [**`ch559/`**（試作・不採用）](./ch559/README_ja.md)
    -   **WCH CH559** の USB ホスト機能と USB Bluetooth ドングルを組み合わせた初期試作版の BLE HID
        キーボードファームウェア（SDCC）。サイズ面の制約により採用を見送りました。詳しくは
        [`ch559/README_ja.md`](./ch559/README_ja.md) を参照してください。
