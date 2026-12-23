# 北纬四十九度

从阿尔泰的雪山，到呼伦贝尔的草原。77 秒，1920×1080，24fps。

成片：[北纬四十九度.mp4](北纬四十九度.mp4)（压缩版；高清原片 182MB，超过 GitHub 单文件上限，未入库）

山形、湖岸和河道来自真实高程数据与 Sentinel-2 卫星影像；光线、云、树、草、马、毡房为电脑渲染；配乐为原创合成。

## 重新渲染

在一个空的工作目录里放入 `src/` 的文件，依次执行：

```sh
pip install numpy scipy pillow rasterio mercantile
mkdir -p geo v font && (cd font && npm pack @expo-google-fonts/noto-serif-sc && tar xzf *.tgz)
python3 prep.py && python3 masks.py && python3 rivermask.py   # 下载并处理地理数据
g++ -O3 -march=native -ffast-math -fopenmp -o r r.cpp
for s in s1 s2 s3 s4 s5 s6 s7 s8 s9; do ./r $s v/$s.mkv; done # 4 核约 75 分钟
python3 mus.py && python3 titles.py && python3 cut.py out.mp4 18
```

## 数据来源

- Contains modified Copernicus Sentinel data 2022, 2024（经 AWS `sentinel-cogs`）
- 高程：Terrain Tiles（AWS `elevation-tiles-prod`）
- 字体：Noto Serif SC（SIL OFL）
