# पत्थर में हज़ार साल · A Thousand Years in Stone

从公元 1010 年的石塔到 2005 年的神庙，一千年里人怎样在石头上留下东西。77 秒，1920×1080，24fps。印地语旁白，印地语与英语字幕，没有配乐。

成片：[a-thousand-years-in-stone.mp4](a-thousand-years-in-stone.mp4)（压缩版；高清原片超过 GitHub 单文件上限，未入库）

九个镜头：亚穆纳河晨雾中的泰姬陵、布里哈迪希瓦拉神庙庭院、沿十三层石塔升镜、泰姬陵水池、哈瓦宫、彩窗长廊、阿克萨达姆神庙、夜间亮灯的石象基座、月升时的泰姬陵。

地形、水系、道路和周边建筑轮廓来自真实数据，树木分布参照卫星影像。四处主体建筑是按公开尺寸做的电脑复原，不是实拍，雕刻细节与实物有出入。彩窗长廊是想象场景：哈瓦宫确有彩色玻璃窗，但没有这条长廊。旁白为合成语音。

## 重新渲染

在一个空的工作目录里放入 `src/` 的文件，依次执行：

```sh
apt-get install -y libembree-dev ffmpeg espeak-ng
pip install numpy scipy pillow rasterio mercantile pyarrow shapely requests torch transformers loguru
pip install --no-deps --ignore-requires-python kokoro==0.9.4 misaki==0.9.4
pip install espeakng-loader phonemizer-fork
mkdir -p geo v vo ti f1 f2 f3
(cd f1 && npm pack @expo-google-fonts/tiro-devanagari-hindi && tar xzf *.tgz)
(cd f2 && npm pack @expo-google-fonts/cormorant-garamond && tar xzf *.tgz)
(cd f3 && npm pack @expo-google-fonts/amiri && tar xzf *.tgz)
U=https://huggingface.co/hexgrad/Kokoro-82M/resolve/main
for f in config.json kokoro-v1_0.pth voices/hm_omega.pt; do curl -L -o vo/$(basename $f) $U/$f; done
python3 prep.py && python3 ov.py                               # 下载高程、卫星影像、建筑与水系
python3 scene.py && python3 tex.py                             # 生成场景数据与雕刻纹理
g++ -O3 -march=native -ffast-math -fopenmp -o in in.cpp -lembree4
for s in s1 s2 s3 s4 s5 s6 s7 s8 s9; do SPP=8 ./in $s v/$s.mkv 0 1 1920; done  # 4 核约 3 小时
python3 tts.py hm_omega && python3 mixv.py
ffmpeg -y -i voice_raw.wav -af "acompressor=threshold=-20dB:ratio=2.2:attack=8:release=160,loudnorm=I=-16:TP=-1.5:LRA=9,aresample=48000" voice.wav
python3 titles.py && python3 cut.py out.mp4 18
```

旁白文稿在 `src/lines.py`。单张静帧：`./in s4 out.png .5 .5 1920`。

## 数据来源

- 建筑、水系、道路：[Overture Maps](https://overturemaps.org)，© OpenStreetMap contributors，ODbL
- Contains modified Copernicus Sentinel data 2021, 2024, 2025（经 AWS `sentinel-cogs`）
- 高程：Terrain Tiles（AWS `elevation-tiles-prod`）
- 光线求交：Intel Embree（Apache-2.0）
- 字体：Tiro Devanagari Hindi、Cormorant Garamond、Amiri（SIL OFL）
- 语音：[Kokoro-82M](https://huggingface.co/hexgrad/Kokoro-82M) `hm_omega`（Apache-2.0）
