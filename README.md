# amp-sim

[![CI](https://github.com/defo-wd/amp-sim/actions/workflows/ci.yml/badge.svg)](https://github.com/defo-wd/amp-sim/actions/workflows/ci.yml)

5150インスパイアのギターアンプシミュレーター。

## 開発フェーズ

| フェーズ | 内容 | 状態 |
|---|---|---|
| Phase 1 | Pythonプロトタイプ（音色方向の確認） | ✅ 完了 |
| Phase 2 | FaustによるDSPコア書き直し + C++自動生成 | 🚧 進行中 |
| Phase 3 | JUCEラッパー → VST3 / AUプラグイン | 📋 予定 |
| Phase 4 | UI実装（2ノブモード＋プリセットブラウザ） | 📋 予定 |

## シグナルチェーン

```
ドライギター WAV
  → プリアンプ    (ゲインステージ、非対称ウェーブシェイピング、12AX7キャラクター)
  → トーンスタック (Bass / Mid / Treble — 5150回路定数ベース)
  → キャビネット  (IRコンボリューション — 合成4x12 / Vintage 30)
  → ウェットギター WAV
```

## クイックスタート

```bash
# 依存パッケージのインストール
pip install -r requirements.txt

# デフォルトプリセット（BZ Lead）で処理
python -m src.main dry_guitar.wav wet_guitar.wav

# パラメーターを直接指定
python -m src.main dry_guitar.wav wet_guitar.wav \
  --gain 0.9 --mid 0.2 --presence 0.8 --channel lead

# 実キャビネットIRを使用
python -m src.main dry_guitar.wav wet_guitar.wav \
  --ir ir/your_cabinet.wav

# テスト実行
pytest tests/
```

## プリセット

| ファイル | 説明 |
|---|---|
| `src/presets/bz_lead.json` | B'z / 松本インスパイアのリードトーン — ハイゲイン、スクープドミッド、プレゼンス強め |

### プリセットパラメーター

| キー | 範囲 | 説明 |
|---|---|---|
| `channel` | `lead` / `clean` | アンプチャンネル |
| `gain` | 0.0 – 1.0 | プリアンプゲイン |
| `bass` | 0.0 – 1.0 | ローシェルフ（100 Hz） |
| `mid` | 0.0 – 1.0 | ピーキングEQ（500 Hz、5150はノーン位置でスクープ） |
| `treble` | 0.0 – 1.0 | ハイシェルフ（3 kHz） |
| `presence` | 0.0 – 1.0 | ハイシェルフ（4 kHz、プリアンプ後段） |
| `volume` | 0.0 – 1.0 | 出力レベル |

## キャビネットIRの使い方

44.1 kHz のモノ/ステレオ WAV ファイルを `ir/` ディレクトリに置き、`--ir` で指定：

```bash
python -m src.main input.wav output.wav --ir ir/my_cab.wav
```

無料IRパック: Celestion Plus、OwnHammer、LRS Free Pack

## ディレクトリ構成

```
amp-sim/
├── src/
│   ├── core/
│   │   ├── preamp.py     # 12AX7二段増幅、非対称ウェーブシェイピング
│   │   ├── tonestack.py  # 5150回路定数ベースのBass/Mid/Treble
│   │   ├── cabinet.py    # IRコンボリューション（合成4x12）
│   │   └── pipeline.py   # シグナルチェーン全体
│   ├── presets/
│   │   └── bz_lead.json  # Bzインスパイアプリセット
│   └── main.py           # CLI（wav in → wav out）
├── faust/                 # Phase 2: Faust DSPソース
│   ├── ampsim.dsp        # フルパイプライン
│   ├── preamp.dsp        # プリアンプ
│   ├── tonestack.dsp     # トーンスタック
│   ├── cabinet.dsp       # キャビネットシミュレーター
│   └── Makefile          # Faust → C++ 生成
├── cpp/
│   └── generated/        # Faust自動生成C++（gitignore対象）
├── ir/                    # キャビネットIRファイル（gitignore対象）
├── samples/               # テスト用ドライ/リファレンス音源（gitignore対象）
├── tests/
│   └── test_pipeline.py
└── requirements.txt
```

## Phase 2: Faust実装

DSPコアを [Faust](https://faust.grame.fr/) で書き直し、C++を自動生成する。

```bash
# Faustのインストール（macOS）
brew install faust

# Faustのインストール（Linux）
# https://faust.grame.fr/downloads/ からバイナリをダウンロード

# C++ヘッダーを生成
cd faust && make

# 生成されたファイル
# cpp/generated/preamp.hpp
# cpp/generated/tonestack.hpp
# cpp/generated/cabinet.hpp
# cpp/generated/ampsim.hpp
```

詳細は [`faust/README.md`](faust/README.md) を参照。

## Standalone 開発環境構築（WSL2 / Linux）

### システム依存パッケージ

```bash
# ビルドツール
sudo apt-get install -y cmake ninja-build pkg-config

# JUCE ビルド依存
sudo apt-get install -y \
    libfreetype-dev libfontconfig-dev \
    libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libgl-dev \
    libasound2-dev libjack-jackd2-dev libpulse-dev \
    libasound2-plugins pulseaudio-utils

# Faust コンパイラ（DSP 変更時のみ必要）
sudo apt-get install -y faust
```

### ビルド

```bash
cmake -S . -B build -G Ninja -DCMAKE_MAKE_PROGRAM=/usr/bin/ninja
ninja -C build
```

### Standalone 起動

```bash
DISPLAY=:0 WAYLAND_DISPLAY=wayland-0 ./build/AmpSim_artefacts/Standalone/AmpSim &
```

### WAV ループ再生でのリアルタイムテスト（WSL2 PulseAudio ルーティング）

WSL2 では実オーディオインターフェースの代わりに PulseAudio 仮想デバイスを使う。

```bash
# 仮想入力デバイスを作成（初回のみ）
PULSE_SERVER=unix:/mnt/wslg/runtime-dir/pulse/native \
    pactl load-module module-null-sink \
    sink_name=ampsim_input sink_properties=device.description=AmpSim_Input

# デフォルト入力ソースを仮想デバイスに向ける
PULSE_SERVER=unix:/mnt/wslg/runtime-dir/pulse/native \
    pactl set-default-source ampsim_input.monitor

# WAV をループ再生して AmpSim に流し込む
cd /path/to/amp-sim
python3 tools/loop_player.py samples/your_dry.wav
```

AmpSim の Audio/MIDI Settings:
- **Input**: PulseAudio Sound Server
- **Output**: PulseAudio Sound Server
- **Feedback Loop**: Mute audio input ✓（チェックを入れる）

### DSP の変更と再ビルド

```bash
# Faust DSP を編集後、C++ を再生成
cd faust && make

# JUCE プラグインを再ビルド
ninja -C ../build
```

### 既知の問題

- WSL2 上では JACK がリアルタイムスケジューリングを取得できず segfault する（PulseAudio ルーティングを使用）
- PulseAudio 経由でブツブツしたノイズが出る場合は Audio buffer size を 1024 以上に上げる

## ロードマップ

- [x] Phase 1: Pythonプロトタイプ — 音色方向の確認
- [ ] Phase 2: FaustでDSPコアを書き直す
- [ ] Phase 2: Faust→C++自動生成の検証
- [ ] Phase 3: JUCEラッパー → VST3 / AUプラグイン
- [ ] Phase 3: コード署名と配布パイプライン
- [ ] Phase 4: 2ノブUIの設計
- [ ] Phase 4: プリセットブラウザ実装
