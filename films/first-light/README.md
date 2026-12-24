# First Light · The Four Ancient Civilisations

用已经渲染好的四部片子剪成的纪录片片头：埃及、巴比伦、印度、中国（只用北京的颐和园和天坛）。77 秒，1920×1080，24fps。英式英语旁白，原创管弦乐配乐，英文字幕，国名旁配各地的古文字：圣书体、楔形文字、婆罗米文和汉字。

成片：[first-light.mp4](first-light.mp4)（压缩版；高清原片超过 GitHub 单文件上限，未入库）

段落：星空，四地的晨光，四国各一段，跟着鼓点的快剪，夜塔化为今天的水塘，四联屏收成一条地平线，片名。剪辑点全部落在节拍上，每小节 68 帧。

这是纪录片风格的原创片头，与任何电视台无关，没有使用其名称、标志或音乐。

画面年代跨度很大，字幕逐个注明：最早的是约公元前 2550 年的吉萨金字塔，最晚的是 18 世纪的颐和园。建筑为电脑复原，不是实拍。快剪里的彩窗长廊是想象场景。旁白为合成语音。

## 重新合成

需要先按另外四部片子的 README 渲染出各自的 `v/*.mkv`，并按下面的名字放在同一级目录：

| 目录 | 来源 |
|---|---|
| `../eg/v/` | [one-river-north](../one-river-north) |
| `../bb/v/` | [gate-of-the-gods](../gate-of-the-gods) |
| `../in/v/` 和 `../in/vo/`（Kokoro 模型） | [a-thousand-years-in-stone](../a-thousand-years-in-stone) |
| `../cn/v/` | [where-the-waters-meet](../where-the-waters-meet) |

```sh
apt-get install -y ffmpeg fluidsynth musescore-general-soundfont
pip install numpy scipy pillow opencv-python-headless mido pyloudnorm torch transformers loguru
pip install --no-deps --ignore-requires-python kokoro==0.9.4 misaki==0.9.4
mkdir -p f vo v st ti out
for p in jost noto-sans-egyptian-hieroglyphs noto-sans-cuneiform noto-sans-brahmi cactus-classical-serif; do
  mkdir -p f/$p && (cd f/$p && npm pack @expo-google-fonts/$p && tar xzf *.tgz); done
U=https://huggingface.co/hexgrad/Kokoro-82M/resolve/main/voices
for n in bm_george bm_lewis; do curl -L -o vo/$n.pt $U/$n.pt; done
python3 -c "import torch;l=lambda n:torch.load(f'vo/{n}.pt',weights_only=True);torch.save(l('bm_george')*.55+l('bm_lewis')*.45,'vo/mix.pt')"
python3 titles.py && python3 tts.py mix && python3 mus.py && python3 mix.py
python3 comp.py v/pic.mkv 0 1848                 # 单进程约 15 分钟，可按帧段分开并行
bash encode.sh
```

`comp.py sheet.png 440,660,1530` 可以只看指定帧。`voice.wav` 是没有配乐的版本。

## 数据来源

- 建筑、水系、道路：[Overture Maps](https://overturemaps.org)，© OpenStreetMap contributors，ODbL
- Contains modified Copernicus Sentinel data 2021–2025（经 AWS `sentinel-cogs`）
- 高程：Terrain Tiles（AWS `elevation-tiles-prod`）
- 乐器采样：MuseScore_General SoundFont（MIT，部分 CC0 / 公有领域）；曲子为原创
- 语音：[Kokoro-82M](https://huggingface.co/hexgrad/Kokoro-82M) `bm_george` 与 `bm_lewis` 混合（Apache-2.0）
- 字体：Jost、Noto Sans Egyptian Hieroglyphs、Noto Sans Cuneiform、Noto Sans Brahmi、Cactus Classical Serif（SIL OFL）
