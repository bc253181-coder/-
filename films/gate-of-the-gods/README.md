# بوابة الآلهة · Gate of the Gods

"巴比伦"的古名意为"众神之门"。影片从清晨的幼发拉底河进城，走过神道和伊什塔尔城门，看王宫、花园和高塔，最后回到今天的遗址。77 秒，1920×1080，24fps。阿拉伯语旁白，阿拉伯语与英语字幕，没有配乐。

成片：[gate-of-the-gods.mp4](gate-of-the-gods.mp4)（压缩版；高清原片超过 GitHub 单文件上限，未入库）

九个镜头：幼发拉底河日出、神道的釉砖狮子、伊什塔尔城门、尼布甲尼撒二世宫殿的王座殿庭院、空中花园、花园里的水帘、埃特曼安基航拍、黄昏点灯的高塔、夜里的高塔化为今天的方形水塘。

哪些有依据，哪些是推测：

- **有依据**：城门的龙与公牛、神道的狮子、王座殿外墙的棕榈柱和狮子、宫殿五座庭院的布局、塔基约 91 米见方，来自考古报告和博物馆资料；今天的方形水塘来自卫星影像和地图。
- **推测**：高塔的高度和上部形制（学界有争议）、塔顶神庙的蓝釉外墙、城门上部、古河道和街巷的走向、民居。
- **想象**：空中花园的样子和位置按古代作者的描述设计，至今没有找到确凿遗迹，字幕里已注明。

旁白为合成语音，全片为电脑复原，不是实拍。

## 重新渲染

在一个空的工作目录里放入 `src/` 的文件，依次执行：

```sh
apt-get install -y libembree-dev ffmpeg
pip install numpy scipy pillow rasterio mercantile pyarrow shapely requests piper-tts
mkdir -p geo v vo ti f1 f2 fonts
(cd f1 && npm pack @expo-google-fonts/amiri && tar xzf *.tgz)
(cd f2 && npm pack @expo-google-fonts/cormorant-garamond && tar xzf *.tgz)
(cd fonts && npm pack @expo-google-fonts/noto-sans-cuneiform && tar xzf *.tgz)
U=https://huggingface.co/rhasspy/piper-voices/resolve/main/ar/ar_JO/kareem/medium
for e in onnx onnx.json; do curl -L -o vo/kareem_medium.$e $U/ar_JO-kareem-medium.$e; done
python3 prep.py && python3 ov.py                 # 下载高程、卫星影像、建筑与水系
python3 city.py && python3 tex.py                # 生成古城、今日遗址与釉砖纹理
g++ -O3 -march=native -ffast-math -fopenmp -o bb bb.cpp -lembree4
for s in s1 s2 s3 s4 s5 s6 s7; do SPP=8 ./bb $s v/$s.mkv 0 1 1920; done   # 4 核约 3 小时
SPP=12 ./bb s8 v/s8.mkv 0 1 1920
SPP=12 ./bb s9 v/s9.mkv 0 1 1920 0 184           # 夜里的高塔
SPP=8 ./bb s10 v/s10.mkv 0 1 1920 144 288        # 今天的遗址，同一机位
python3 tts.py
ffmpeg -y -i voice_raw.wav -af "acompressor=threshold=-20dB:ratio=2.2:attack=8:release=160,loudnorm=I=-16:TP=-1.5:LRA=9,aresample=48000" voice.wav
python3 titles.py && python3 cut.py out.mp4 18
```

旁白文稿在 `src/lines_ar.py`。单张静帧：`./bb s4 out.png .5 .5 1920`。

## 数据来源

- 今日遗址的建筑、水系、道路：[Overture Maps](https://overturemaps.org)，© OpenStreetMap contributors，ODbL
- Contains modified Copernicus Sentinel data 2023（经 AWS `sentinel-cogs`）
- 高程：Terrain Tiles（AWS `elevation-tiles-prod`）
- 光线求交：Intel Embree（Apache-2.0）
- 字体：Amiri、Cormorant Garamond、Noto Sans Cuneiform（SIL OFL）
- 语音：[Piper](https://huggingface.co/rhasspy/piper-voices) `ar_JO-kareem-medium`；模型说明没有写清训练数据的使用条款，商用前请先确认
