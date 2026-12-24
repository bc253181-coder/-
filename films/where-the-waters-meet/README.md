# 众水归津 · Where the Waters Meet

跟着水走，从昆明湖到天津三岔河口。77 秒，1920×1080，24fps。普通话旁白，中文与英文字幕，没有配乐。

成片：[众水归津.mp4](众水归津.mp4)（压缩版；高清原片超过 GitHub 单文件上限，未入库）

九个镜头：清晨的昆明湖与万寿山、佛香阁、十七孔桥、天坛祈年殿、天坛中轴、直隶总督署大门、总督署院落、黄昏的天津之眼、天津之眼夜景。

地形、水系、道路和建筑轮廓来自真实数据，树木分布参照卫星影像。建筑是按公开尺寸做的电脑复原，不是实拍。旁白为合成语音。

## 重新渲染

在一个空的工作目录里放入 `src/` 的文件，依次执行：

```sh
apt-get install -y libembree-dev ffmpeg
pip install numpy scipy pillow rasterio mercantile pyarrow shapely requests torch transformers loguru soundfile \
  jieba cn2an pypinyin pypinyin-dict ordered-set
pip install --no-deps --ignore-requires-python kokoro==0.9.4 misaki==0.9.4
mkdir -p geo v vo ti f1 f2
(cd f1 && npm pack @expo-google-fonts/noto-serif-sc && tar xzf *.tgz)
(cd f2 && npm pack @expo-google-fonts/cormorant-garamond && tar xzf *.tgz)
U=https://huggingface.co/hexgrad/Kokoro-82M-v1.1-zh/resolve/main
for f in config.json kokoro-v1_1-zh.pth voices/zm_010.pt; do curl -L -o vo/$(basename $f) $U/$f; done
python3 prep.py && python3 ov.py                               # 下载高程、卫星影像、建筑与水系
python3 scene.py && python3 shore_plaque.py                    # 生成场景数据
g++ -O3 -march=native -ffast-math -fopenmp -o cn cn.cpp -lembree4
for s in s1 s2 s3 s4 s5 s6 s7 s8 s9; do SPP=8 ./cn $s v/$s.mkv; done  # 4 核约 2 小时
python3 tts.py zm_010 && python3 mixv.py
ffmpeg -y -i voice_raw.wav -af "acompressor=threshold=-20dB:ratio=2.2:attack=8:release=160,loudnorm=I=-16:TP=-1.5:LRA=9,aresample=48000" voice.wav
python3 titles.py && python3 cut.py out.mp4 18
```

旁白文稿在 `src/lines.py`。单张静帧：`./cn s4 out.png .5 .5 1920`。

## 数据来源

- 建筑、水系、道路：[Overture Maps](https://overturemaps.org)，© OpenStreetMap contributors，ODbL
- Contains modified Copernicus Sentinel data 2024（经 AWS `sentinel-cogs`）
- 高程：Terrain Tiles（AWS `elevation-tiles-prod`）
- 光线求交：Intel Embree（Apache-2.0）
- 字体：Noto Serif SC、Cormorant Garamond（SIL OFL）
- 语音：[Kokoro-82M-v1.1-zh](https://huggingface.co/hexgrad/Kokoro-82M-v1.1-zh) `zm_010`（Apache-2.0）
