# ビルドガイド

![Gboard DIY](./images/diy.webp)

[プロジェクトの概要はこちら](./README_ja.md)

## ファイル一覧

- `stls/` : ケース・機構用 3D モデル (STL)
- [`board/`](./board/README_ja.md) : 回路・電子部品に関するドキュメント
- [`firmware/`](./firmware/README_ja.md) : ファームウェア開発リソース一式
- `firmware/prebuilt/` : コンパイル済みファームウェアバイナリ

## 筐体の組み立て

### 必要な部品 (BOM)

#### 3Dプリント品

| プレビュー | 部品名 | ファイル | 数量 | 備考 |
| :-: | :--- | :--- | :-: | :--- |
| ![Base_Roller](./images/previews/Base_Roller.svg) | Base_Roller | [`Base_Roller.stl`](./stls/Base_Roller.stl) | 2 | ベース部回転ローラー |
| ![Base_Side](./images/previews/Base_Side.svg) | Base_Side | [`Base_Side.stl`](./stls/Base_Side.stl) | 2 | ベース部左右メインサイドフレーム |
| ![BaseCoverL](./images/previews/BaseCoverL.svg) | BaseCoverL | [`BaseCoverL.stl`](./stls/BaseCoverL.stl) | 1 | ベース部 左側面カバー |
| ![BaseCoverR](./images/previews/BaseCoverR.svg) | BaseCoverR | [`BaseCoverR.stl`](./stls/BaseCoverR.stl) | 1 | ベース部 右側面カバー |
| ![BottomTube](./images/previews/BottomTube.svg) | BottomTube | [`BottomTube.stl`](./stls/BottomTube.stl) | 3 | 外径21mm 内径18mm L70mm のパイプも可 |
| ![BottomTubePlate](./images/previews/BottomTubePlate.svg) | BottomTubePlate | [`BottomTubePlate.stl`](./stls/BottomTubePlate.stl) | 1 | 下部チューブ軸受・保持プレート |
| ![Box](./images/previews/Box.svg) | Box | [`Box.stl`](./stls/Box.stl) | 1 | メイン筐体 |
| ![Cover_BottomL](./images/previews/Cover_BottomL.svg) | Cover_BottomL | [`Cover_BottomL.stl`](./stls/Cover_BottomL.stl) | 1 | 下部左側面カバー |
| ![Cover_Top_L](./images/previews/Cover_Top_L.svg) | Cover_Top_L | [`Cover_Top_L.stl`](./stls/Cover_Top_L.stl) | 1 | 上部左側面カバー |
| ![Cover_Top_R](./images/previews/Cover_Top_R.svg) | Cover_Top_R | [`Cover_Top_R.stl`](./stls/Cover_Top_R.stl) | 1 | 上部右側面カバー |
| ![Cover_wAtom](./images/previews/Cover_wAtom.svg) | Cover_wAtom | [`Cover_wAtom.stl`](./stls/Cover_wAtom.stl) | 1 | ATOMS3 Lite 取付用スロット付きカバー |
| ![MotorSupport](./images/previews/MotorSupport.svg) | MotorSupport | [`MotorSupport.stl`](./stls/MotorSupport.stl) | 1 | モーター＆ドライバー保持ブラケット |
| ![SidePlate_Bottom_L](./images/previews/SidePlate_Bottom_L.svg) | SidePlate_Bottom_L | [`SidePlate_Bottom_L.stl`](./stls/SidePlate_Bottom_L.stl) | 1 | 下部左インナーサイドプレート |
| ![SidePlate_Bottom_R](./images/previews/SidePlate_Bottom_R.svg) | SidePlate_Bottom_R | [`SidePlate_Bottom_R.stl`](./stls/SidePlate_Bottom_R.stl) | 1 | 下部右インナーサイドプレート |
| ![SidePlate_Top](./images/previews/SidePlate_Top.svg) | SidePlate_Top | [`SidePlate_Top.stl`](./stls/SidePlate_Top.stl) | 2 | 上部インナーサイドプレート |
| ![SprocketA](./images/previews/SprocketA.svg) | SprocketA | [`SprocketA.stl`](./stls/SprocketA.stl) | 4 | スプロケットA（片面にのみ突起あり） |
| ![SprocketB](./images/previews/SprocketB.svg) | SprocketB | [`SprocketB.stl`](./stls/SprocketB.stl) | 6 | スプロケットB（両面に突起があり、両面の突起の角度が同じ） |
| ![SprocketC](./images/previews/SprocketC.svg) | SprocketC | [`SprocketC.stl`](./stls/SprocketC.stl) | 6 | スプロケットC（両面に突起があり、両面の突起の角度がずれている） |
| ![Stay](./images/previews/Stay.svg) | Stay | [`Stay.stl`](./stls/Stay.stl) | 2 | t2mm 12×117.2mm |
| ![Belt](./images/previews/Belt.svg) | Belt | [`Belt.stl`](./stls/Belt.stl) | 116 | コンベアベルトのコマ（29個×4列） |

#### 機械部品・ねじ類

| 品名 | 数量 | 備考・参考リンク |
| :--- | :-: | :--- |
| 3mm L105mm シャフト | 2 | [参考リンク](https://www.amazon.co.jp/dp/B0DS8YLN65)（こちらを105mmにカット） |
| Insert Nut M4 x 4mm x 5mm | 14 | [参考リンク1](https://www.amazon.co.jp/dp/B0DJ8C9PJN) / [参考リンク2](https://www.amazon.co.jp/dp/B0FFGZKGJC) |
| Insert Nut M2.5 x 3.5mm x 3.5mm | 22 | [参考リンク](https://www.amazon.co.jp/dp/B0FVD9XB56) |
| 六角穴付イモネジ M2.5 x 4mm | 4 | [参考リンク](https://www.amazon.co.jp/dp/B0F4Q98MY7) |
| 六角穴付きボルト M4 x 8mm | 12 | [参考リンク](https://www.amazon.co.jp/dp/B0DDWLZYRK) |
| 六角穴付きボルト M4 x 6mm | 2 | [参考リンク](https://www.amazon.co.jp/dp/B002A5KK76) |
| 六角穴付きボルト M2.5 x 8mm | 18 | [参考リンク](https://www.amazon.co.jp/dp/B0FLYCZ4R2) |
| タイミングプーリー 2GT ベルト幅6mm 20T 穴径3mm | 2 | [参考リンク](https://www.amazon.co.jp/dp/B09Y1N3WXT) |
| タイミングベルト 2GT 幅6mm 長さ118mm (118-2GT-6) | 1 | [参考リンク](https://www.amazon.co.jp/dp/B00TXEPRVG) |
| ベアリング 623ZZ 内径3mm 外径10mm 幅4mm | 4 | [参考リンク](https://www.amazon.co.jp/dp/B0G6ZG3Z8F) |
| ベアリング MR63ZZ 内径3mm 外径6mm 幅2.5mm | 1 | [参考リンク](https://www.amazon.co.jp/dp/B0CFZQRL8C) |
| 3mmシャフトカラー 8mm外径 4mm幅 | 3 | [参考リンク](https://www.amazon.co.jp/dp/B0CQNYN2N6) |

#### 電子部品

| 品名 | 数量 | 備考・参考リンク |
| :--- | :-: | :--- |
| モータードライバー DRV8833 | 1 | [参考リンク](https://www.amazon.co.jp/dp/B098Q24ZV9) |
| DC6V N20メタルギアードモーター 3mmシャフト 150RPM | 1 | [参考リンク](https://www.amazon.co.jp/dp/B0FZFKGC6F) |
| ATOMS3 Lite | 1 | [参考リンク](https://www.switch-science.com/products/8778) |
| 2.54mm ピンヘッダ 4P | 1 | [参考リンク](https://www.amazon.co.jp/dp/B0829W3T8Q) |
| 2.54mm ピンヘッダ 5P | 1 | |
| 220μF 電解コンデンサ | 1 | [参考リンク](https://www.amazon.co.jp/dp/B07D3P2NFY) |
| 0.1μF セラミックコンデンサ | 1 | [参考リンク](https://www.amazon.co.jp/dp/B079YJ78VS) |
| ロープロファイルスイッチ (Kailh Choc V1) | 114 | [参考リンク](https://shop.yushakobo.jp/collections/all-switches/products/pg1350) |
| ロープロファイルキーキャップ (Kailh Choc V1) | 114 | [参考リンク](https://shop.yushakobo.jp/collections/choc-v1-keycaps/products/pg1350cap-blank) |

### 組み立て

#### Step 1: 3Dプリント部品の準備とインサートナットの圧入

1. 上記部品表の 3D プリント部品（全20種・計154個）を出力します。`BottomTube`（3個）は外径 21mm・内径 18mm・長さ 70mm のパイプで代用することも可能です。
2. はんだごて等を使用して、M4 インサートナット（14個）を `Base_Side`（1箇所×2個）、`Base_Roller`（両端2箇所×2個）、および `Box`（両側面4箇所×2面）に熱圧入します。

![M4インサートナットの圧入](./images/insert_nut.webp)

3. M2.5 インサートナット（22個）を `MotorSupport`（2箇所）、`BottomTubePlate`（2箇所）、`SprocketA` のボス側面（1箇所×4個）、`Base_Side`（2箇所×2個）、`SidePlate_Top`（2箇所×2個）、`SidePlate_Bottom_L`（3箇所）、および `SidePlate_Bottom_R`（3箇所）に熱圧入します。

![M2.5インサートナットの圧入](./images/insert_nut2.webp)

#### Step 2: ベースの組み立て

1. `MotorSupport` に DC6V N20 メタルギアードモーター（150RPM）とモータードライバー `DRV8833` を取り付けます。
2. `BottomTube`（3個）、`Base_Roller`（2個）、`Base_Side`（2個）、`BottomTubePlate`（1個）、および `MotorSupport`（1個）を組み合わせてベース部を組み立て、M4 六角穴付きボルトで固定します。電源ケーブルは `BottomTubePlate` の穴から `BottomTube` の内部を通して配線します。

![ベースの組み立て](./images/base.webp)

#### Step 3: シャフト・スプロケットの組み立て

1. 3mm シャフト（長さ 105mm、2本）のそれぞれに、スプロケットを **`SprocketA`、`SprocketB`、`SprocketC`、`SprocketB`、`SprocketC`、`SprocketB`、`SprocketC`、`SprocketA`** の順（1本あたり8個、2本で計16個）に通し、両端に `623ZZ` ベアリングを通します（計4個）。1本は両端、もう1本は片方を 3mm シャフトカラーで止めます（計3個）。
2. `SprocketA` のボス穴に六角穴付イモネジ（M2.5 × 4mm、4個）を締め込み、シャフトに固定します。

![スプロケット・ローラーの組み立て](./images/roller.webp)

#### Step 4: フレーム・駆動機構の組み立て

1. メイン筐体 `Box` を中央に配置し、シャフトを挟み込むようにして `SidePlate_Bottom_L`、`SidePlate_Bottom_R`、`SidePlate_Top`（2個）、および連結補強用の `Stay`（2個）を六角穴付きボルト（M4 × 8mm、M4 × 6mm、M2.5 × 8mm）で締結します。
2. モーターの 3mm 軸と、シャフトの残りの端（シャフトカラーを付けていない側）に 2GT タイミングプーリー（20T、計2個）を取り付けます。
3. モーター側のプーリーと駆動シャフト側のプーリーに 2GT タイミングベルト（118-2GT-6、幅 6mm、長さ 118mm）を掛けます。
4. [基板組立ガイド](./board/README_ja.md)を参考にキーボードベルトを作り、ローラー群に巻き付けます。

![フレーム・駆動機構の組み立て](./images/entire.webp)

#### Step 5: 電装系の組み付け

1. `Cover_wAtom` の専用スロットに `ATOMS3 Lite` を装着し、`DRV8833` およびコンデンサ（220μF 電解コンデンサ、0.1μF セラミックコンデンサ）を配線します。

#### Step 6: 外装カバーの取り付け

1. 外装カバー（`BaseCoverL`、`BaseCoverR`、`Cover_BottomL`、`Cover_wAtom`、`Cover_Top_L`、`Cover_Top_R`）を側面から取り付け、六角穴付きボルト（M2.5 × 8mm、14個）で固定して完成です。
