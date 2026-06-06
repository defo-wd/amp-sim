# Phase 2: Faust DSPコア

## ファイル構成

| ファイル | 役割 |
|---|---|
| `preamp.dsp` | 12AX7二段増幅、非対称ウェーブシェイピング |
| `tonestack.dsp` | Bass/Mid/Treble（5150回路定数ベース） |
| `cabinet.dsp` | 合成4x12キャビネット（Vintage 30近似） |
| `ampsim.dsp` | フルパイプライン（上記3つの統合） |

## Faustのインストール

```bash
# macOS
brew install faust

# Linux (Ubuntu/Debian)
sudo apt install faust

# または公式バイナリ
# https://faust.grame.fr/downloads/
```

## C++ヘッダーの生成

```bash
cd faust
make          # cpp/generated/*.hpp を生成
make check    # 構文チェックのみ（コード生成なし）
make clean    # 生成ファイルを削除
```

## 生成されるファイル

```
cpp/generated/
├── preamp.hpp
├── tonestack.hpp
├── cabinet.hpp
└── ampsim.hpp
```

各 `.hpp` は JUCE の `AudioProcessor` に直接 `#include` できる。

## Phase 3 への引き継ぎ

- `cabinet.dsp` は合成IRのみ実装。実機IRは JUCE 層で `juce::dsp::Convolution` を使用し `ir/` 配下の WAV を読み込む。
- `ampsim.hpp` の `mydsp` クラスを `PluginProcessor` に組み込む。

## パラメーター一覧

| パラメーター | 範囲 | デフォルト | 説明 |
|---|---|---|---|
| `gain` | 0.0–1.0 | 0.85 | プリアンプゲイン |
| `bass` | 0.0–1.0 | 0.55 | ローシェルフ（100 Hz） |
| `mid` | 0.0–1.0 | 0.30 | ピーキングEQ（500 Hz） |
| `treble` | 0.0–1.0 | 0.65 | ハイシェルフ（3 kHz） |
| `presence` | 0.0–1.0 | 0.75 | プレゼンス（4 kHz） |
| `volume` | 0.0–1.0 | 0.80 | 出力レベル |
