# 一河向北 · نهر نحو الشمال · A River Runs North

沿着尼罗河，从努比亚走到吉萨。77 秒，1920×1080，24fps。阿拉伯语旁白，阿拉伯语与英语字幕，没有配乐。

成片：[一河向北.mp4](一河向北.mp4)（压缩版；高清原片超过 GitHub 单文件上限，未入库）

九个镜头：卢克索河谷、阿布辛贝勒神庙、阿斯旺大坝、尼罗河帆船、卡纳克神庙、西岸热气球、吉萨金字塔、狮身人面像、金字塔星空。

地形和河道来自真实高程数据与 Sentinel-2 卫星影像。建筑是按公开尺寸做的电脑复原，不是实拍。旁白为合成语音。

## 重新渲染

在一个空的工作目录里放入 `src/` 的文件，依次执行：

```sh
pip install numpy scipy pillow rasterio mercantile piper-tts
mkdir -p geo v vo hf f1 f2
(cd hf && npm pack @expo-google-fonts/noto-sans-egyptian-hieroglyphs && tar xzf *.tgz)
(cd f1 && npm pack @expo-google-fonts/amiri && tar xzf *.tgz)
(cd f2 && npm pack @expo-google-fonts/cormorant-garamond && tar xzf *.tgz)
U=https://huggingface.co/rhasspy/piper-voices/resolve/main/ar/ar_JO/kareem/medium/ar_JO-kareem-medium.onnx
curl -L -o vo/kareem_medium.onnx $U && curl -L -o vo/kareem_medium.onnx.json $U.json
python3 prep.py && python3 masks.py && python3 tex.py          # 下载并处理地理数据、贴图
g++ -O3 -march=native -ffast-math -fopenmp -o r r.cpp
for s in s1 s2 s3 s4 s5 s6 s7 s8 s9; do ./r $s v/$s.mkv; done  # 4 核约 2 小时
python3 tts.py && ffmpeg -y -i voice_raw.wav -af "acompressor=threshold=-20dB:ratio=2.2:attack=8:release=160,loudnorm=I=-16:TP=-1.5:LRA=9,aresample=48000" -c:a pcm_s16le voice.wav
python3 titles.py && python3 cut.py out.mp4 18
```

旁白文稿在 `src/vo.py`。

## 数据来源

- Contains modified Copernicus Sentinel data 2022, 2024（经 AWS `sentinel-cogs`）
- 高程：Terrain Tiles（AWS `elevation-tiles-prod`）
- 字体：Amiri、Cormorant Garamond、Noto Sans Egyptian Hieroglyphs（SIL OFL）
- 语音：[Piper](https://huggingface.co/rhasspy/piper-voices) `ar_JO-kareem-medium`。其模型卡没有写明数据集的使用条款，商用前请先确认
