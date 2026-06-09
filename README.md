# amp-sim

[![CI](https://github.com/defo-wd/amp-sim/actions/workflows/ci.yml/badge.svg)](https://github.com/defo-wd/amp-sim/actions/workflows/ci.yml)

## クイックスタート

```bash
pip install -r requirements.txt

# プリセットを指定して処理
python3 -c "
import json, numpy as np
from scipy.io import wavfile
from src.core.pipeline import Pipeline

sr, data = wavfile.read('samples/test_dry_riff.wav')
data = data.astype(np.float32) / 32768.0

with open('src/presets/heisei_od.json') as f:
    preset = json.load(f)

out = Pipeline(sample_rate=sr).process(data, preset)
wavfile.write('output.wav', sr, (out * 32767).astype(np.int16))
"

# デモサンプルを一括レンダリング（全プリアンプ × 全トーンスタック）
python3 tools/render_demo.py
```

---

## シグナルチェーン

```
ドライギター
  │
  ├─[Definition EQ]  プリゲイン前の高域シェルフ — どの倍音が歪むかを決定
  │
  ▼
  Preamp Model      非対称ウェーブシェイピング + 動的バイアス + 4xオーバーサンプリング
  │
  ├─[Clarity EQ]    ポストゲインの中域透明感調整
  │
  ▼
  Tonestack Model   Bass / Mid / Treble — 各モデルで回路特性が異なる
  │
  ├─[Power Amp Sag] エンベロープ追従ゲイン圧縮 — アタックのブルーム感
  │
  ▼
  Cabinet IR        インパルス応答コンボリューション（合成4x12）
  │
  ▼
  出力
```

---


## パラメーター一覧

| キー | 型 | デフォルト | 説明 |
|------|----|-----------|------|
| `_preamp` | string | `"5150"` | プリアンプモデル: `5150` / `jcm800` / `rectifier` / `fender` |
| `_tonestack` | string | `"5150"` | トーンスタックモデル: `5150` / `marshall` / `fender` / `kemper` |
| `channel` | string | `"lead"` | チャンネル: `lead` / `clean` |
| `gain` | 0.0–1.0 | 0.8 | プリアンプゲイン（歪みの量） |
| `bass` | 0.0–1.0 | 0.5 | 低域（モデルにより周波数・特性が異なる） |
| `mid` | 0.0–1.0 | 0.4 | 中域（Marshallは0.5以下でスクープ専用） |
| `treble` | 0.0–1.0 | 0.6 | 高域 |
| `presence` | 0.0–1.0 | 0.5 | プリアンプ後段の高域シェルフ |
| `definition` | 0.0–1.0 | 0.5 | プリゲイン前の高域シェルフ（ビンテージ↔モダン） |
| `clarity` | 0.0–1.0 | 0.0 | ポストゲインの700 Hz中域透明感調整 |
| `sag` | 0.0–1.0 | 0.0 | パワーアンプ電源サグ（0=タイト、高=ブルーム） |
| `volume` | 0.0–1.0 | 0.8 | 最終出力レベル |

---

## ディレクトリ構成

```
amp-sim/
├── src/
│   ├── core/
│   │   ├── preamps/
│   │   │   ├── base.py             # 過負荷サンプリング・動的バイアス・非対称クリップ
│   │   │   ├── preamp_5150.py
│   │   │   ├── preamp_jcm800.py
│   │   │   ├── preamp_rectifier.py
│   │   │   └── preamp_fender.py
│   │   ├── tonestacks/
│   │   │   ├── base.py             # IIRフィルタヘルパー
│   │   │   ├── tonestack_5150.py
│   │   │   ├── tonestack_marshall.py
│   │   │   ├── tonestack_fender.py
│   │   │   └── tonestack_kemper.py # 7 kHz Treble shelf, RBJ filter
│   │   ├── cabinet.py              # IRコンボリューション
│   │   └── pipeline.py             # シグナルチェーン全体（definition/clarity/sag含む）
│   ├── presets/
│   │   ├── heisei_od.json
│   │   ├── modern_dist.json
│   │   ├── clear_clean.json
│   │   ├── bz_lead.json
│   │   └── 164_ao_lead.json
│   └── main.py
├── cpp/
│   ├── dsp/                        # JUCE DSPクラス (AmpChain, Preamp*, Tonestack*, Cabinet)
│   └── plugin/                     # JUCEプラグイン (PluginProcessor/Editor)
├── tools/
│   └── render_demo.py              # 全モデル組み合わせのデモWAVレンダリング
├── samples/
│   ├── test_dry_*.wav              # テスト用ドライ音源
│   ├── demo/                       # モデル比較サンプル（tonestack×preamp）
│   └── presets/                    # プリセット別レンダリング結果
├── ir/                             # キャビネットIRファイル（gitignore）
├── tests/
└── requirements.txt
```

---

## キャビネットIRの差し替え

44.1 kHz のモノ/ステレオ WAV を `ir/` に置いて `--ir` で指定：

```bash
python3 -c "
from src.core.pipeline import Pipeline
...
" --ir ir/your_cab.wav
```

無料IRパック: Celestion Plus、OwnHammer、LRS Free Pack

---

## C++ / VSTビルド（WSL2 / Linux）

### 依存パッケージ

```bash
sudo apt-get install -y cmake ninja-build pkg-config \
    libfreetype-dev libfontconfig-dev \
    libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libgl-dev \
    libasound2-dev libjack-jackd2-dev libpulse-dev
```

### ビルド

```bash
cmake -S . -B build -G Ninja
ninja -C build
```

### Standalone 起動

```bash
DISPLAY=:0 ./build/AmpSim_artefacts/Standalone/AmpSim
```

### WSL2でのリアルタイムテスト（PulseAudio）

```bash
# 仮想入力デバイスを作成（初回のみ）
PULSE_SERVER=unix:/mnt/wslg/runtime-dir/pulse/native \
    pactl load-module module-null-sink \
    sink_name=ampsim_input sink_properties=device.description=AmpSim_Input

PULSE_SERVER=unix:/mnt/wslg/runtime-dir/pulse/native \
    pactl set-default-source ampsim_input.monitor

# WAVをループ再生してプラグインに流し込む
python3 tools/loop_player.py samples/test_dry_riff.wav
```

AmpSim の Audio/MIDI Settings: Input/Output を PulseAudio に設定し、Feedback Loop → Mute audio input をオン。

---

## ロードマップ

- [x] Phase 1: Pythonプロトタイプ — 音色モデルの設計・検証
- [x] Phase 1: プリアンプ4モデル / トーンスタック4モデルのモジュール化
- [x] Phase 1: 4xオーバーサンプリング / 動的バイアス / パワーアンプサグ
- [x] Phase 1: Definition / Clarity パラメーター追加
- [x] Phase 2: JUCEリアルタイムVST（AmpChain C++）
- [ ] Phase 3: DefinitionとClarityをVSTパラメーターに追加
- [ ] Phase 3: コード署名と配布パイプライン
- [ ] Phase 4: UIデザイン（2ノブモード + プリセットブラウザ）
