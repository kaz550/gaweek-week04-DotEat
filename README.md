# 🎮 Game A Week - Week4

## Dot Eat Game (DxLib C++)

DxLib + C++ で制作した 2Dドットイートゲームです。
1週間で完成させる「Game A Week」チャレンジ第4作目です。

---

# 📸 Screenshots

| Title                        | Game                        | Result                        |
| ---------------------------- | --------------------------- | ----------------------------- |
| ![](assets/images/title.png) | ![](assets/images/game.png) | ![](assets/images/result.png) |

---

# 🎮 ゲーム概要

プレイヤーを操作してフィールド上のドットを回収しながら、敵を避けたり撃破したりしてスコアを伸ばすゲームです。

* 解像度：1280 × 720
* 目標FPS：60（最低30FPS保証）
* タイルマップ（21×21）による迷路構造
* グリッドベース移動（1マス単位）
* ドット回収によるスコア加算
* パワーフードで敵を弱体化
* ステージ進行で敵が増加（難易度上昇）

---

# 🕹 操作方法

| 操作      | キーボード         | パッド         |
| ------- | ------------- | ----------- |
| 上移動     | ↑ / W         | D-Pad Up    |
| 下移動     | ↓ / S         | D-Pad Down  |
| 左移動     | ← / A         | D-Pad Left  |
| 右移動     | → / D         | D-Pad Right |
| 決定      | Enter / Space | A           |
| 戻る      | Esc           | B           |
| FPS表示切替 | F1            | -           |
| 強制LOW品質 | F2            | -           |

※キー押しっぱなしで移動可能

---

# 🧠 ゲームルール

* ドット取得でスコア +10
* パワーフード取得でスコア +50 ＆ 敵が弱体化
* 弱体化中は敵を撃破可能（+200）
* 通常時に敵へ接触するとミス（残機減少）
* 残機が0でゲームオーバー
* 全ドット回収でステージクリア
* ステージが進むごとに敵が1体増加

---

# 🛠 開発環境

* OS : Windows 10 / 11
* 言語 : C++
* IDE : Visual Studio 2022
* ライブラリ : DxLib

---

# 🚀 セットアップ手順（DxLib含む）

## ① DxLib をダウンロード

1. 公式サイトから最新版をダウンロード
   👉 [https://dxlib.xsrv.jp/](https://dxlib.xsrv.jp/)

2. 「VisualStudio用」を選択

3. zipを解凍

---

## ② Visual Studio プロジェクト作成

1. Visual Studio を起動
2. 「新しいプロジェクト」
3. **空のプロジェクト（C++）** を選択
4. プロジェクト名を設定（例：DotEatGame）
5. 作成

---

## ③ DxLib をプロジェクトに組み込む

### 1. DxLib のファイルをコピー

```
DxLib.lib
DxLib.h
DxLib.dll
```

※ 64bitで作る場合は x64 用を使用

---

### 2. インクルード設定

**C/C++ → 全般 → 追加のインクルードディレクトリ**

```
DxLibのフォルダパス
```

---

### 3. ライブラリ設定

**リンカー → 全般 → 追加のライブラリディレクトリ**

```
DxLibのフォルダパス
```

**リンカー → 入力 → 追加の依存ファイル**

```
DxLib.lib
```

---

### 4. 文字セット設定

→ 「マルチバイト文字セットを使用する」

---

### 5. C++標準を C++17 以上に設定（重要）

```
ISO C++17 (/std:c++17)
```

---

### 6. NOMINMAX を追加

```
NOMINMAX
```

---

## ④ ソースコード追加

このリポジトリの `src/` 以下をプロジェクトに追加。

---

## ⑤ assets フォルダ配置

```text
assets/
bgm.wav
se_decide.wav
se_back.wav
se_dot.wav
se_power.wav
se_eat.wav
se_miss.wav
```

---

## ⑥ ビルド

* Release
* x64（推奨）

---

# 📂 ディレクトリ構成

```text
src/
Core/
Scene/
Game/
Input/
Audio/
Render/
assets/
README.md
```

---

# ⚙ パフォーマンス設計

* 1秒平均FPS計測
* FPS < 30 で自動的に LOW品質へ

LOW時の軽量化：

* 描画負荷の軽減
* エフェクト簡略化

---

# 🔊 使用素材

* BGM :
* SE  :

※各素材のライセンスに従ってください

---

# 📜 ライセンス

This project is released under the MIT License.

---

# 🧭 Game A Week について

毎週1本ゲームを完成させる挑戦企画。

* Week01 : Dodge Drop
* Week02 : BreakForge
* Week03 : Snake Game
* Week04 : Dot Eat Game

---

# ✨ 今後の改善予定

* 敵ごとの個性（色・速度・AI差分）
* ステージごとのマップ変化
* サウンド・演出強化
* ハイスコア保存
* unique_ptr化（new/delete削減）
