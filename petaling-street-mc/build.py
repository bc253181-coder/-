#!/usr/bin/env python3
"""Petaling Street (茨厂街), Kuala Lumpur, for Minecraft Bedrock.

A hand-drawn, approximate layout: streets, rows of shophouses, Guan Di Temple,
Sri Mahamariamman Temple, Central Market and the Klang River, plus the night
market: paifang gates, the green canopy, stalls and red lanterns.

It writes an OSM file for Arnis (https://github.com/louis-e/arnis) in block
coordinates converted to lat/lon, and a block list that a small local Arnis
patch (env ARNIS_EXTRA_BLOCKS) stamps into the world before saving.

Usage: python3 build.py <path-to-arnis-binary> <output-dir>
"""
import os, random, subprocess, sys, zipfile, shutil

# ---- grid <-> lat/lon (Arnis "local" projection is linear over the bbox) ----
MIN_LAT, MIN_LNG, MAX_LAT, MAX_LNG = 3.1425, 101.6960, 3.145195, 101.698339
W, H = 260, 300  # blocks (x east, z south), as Arnis reports for this bbox

def ll(x, z):
    return (MIN_LAT + (1 - z / H) * (MAX_LAT - MIN_LAT),
            MIN_LNG + x / W * (MAX_LNG - MIN_LNG))

random.seed(7)
nodes, ways = [], []
nid = [0]

def node(x, z, tags=None):
    nid[0] += 1
    lat, lng = ll(x, z)
    nodes.append((nid[0], lat, lng, tags or {}))
    return nid[0]

def way(pts, tags, closed=False):
    ids = [node(x, z) for x, z in pts]
    if closed:
        ids.append(ids[0])
    ways.append((ids, tags))

def rect(x1, z1, x2, z2, tags):
    way([(x1, z1), (x2, z1), (x2, z2), (x1, z2)], tags, closed=True)

# ---- streets ----
ROAD = dict(highway='tertiary', lanes='2')
way([(20, 97), (259, 97)], dict(ROAD, name='Jalan Tun Tan Cheng Lock', highway='secondary'))
way([(105, 0), (105, 299)], dict(ROAD, name='Jalan Tun H.S. Lee'))
way([(245, 0), (245, 299)], dict(ROAD, name='Jalan Sultan'))
way([(105, 195), (259, 195)], dict(highway='residential', name='Jalan Hang Lekir'))
way([(28, 0), (28, 97)], dict(highway='pedestrian', name='Jalan Hang Kasturi'))
way([(175, 97), (175, 299)], dict(highway='pedestrian', name='Jalan Petaling'))
way([(21, 98), (21, 299)], dict(highway='footway', name='Klang riverside walk'))

# ---- river ----
rect(0, 0, 17, 299, dict(natural='water', water='river', name='Sungai Klang'))
for z in range(8, 296, 14):
    node(23, z, dict(natural='tree'))

# ---- landmarks ----
rect(36, 16, 96, 80, {'building': 'retail', 'name': 'Central Market (Pasar Seni)',
     'building:levels': '2', 'building:colour': '#8ecae6', 'roof:colour': '#f1faee', 'roof:shape': 'flat'})
rect(68, 118, 98, 150, {'building': 'temple', 'name': 'Guan Di Temple',
     'building:levels': '1', 'building:colour': '#b22222', 'roof:colour': '#2a9d8f', 'roof:shape': 'hipped'})
rect(62, 204, 90, 246, {'building': 'temple', 'name': 'Sri Mahamariamman Temple',
     'building:levels': '2', 'building:colour': '#f4e3b5', 'roof:colour': '#e9c46a', 'roof:shape': 'flat'})
# (the gopuram tower is hand-built below, with the night-market details)

# ---- shophouses ----
PASTEL = ['#f4d58d', '#e9c46a', '#a8dadc', '#f1faee', '#e76f51', '#90be6d', '#ffffff', '#f4a261', '#cdb4db', '#ffcad4']

def shop_row(x1, x2, z1, z2, levels=(2, 3), step=6):
    z = z1
    while z + 3 <= z2:
        zz = min(z + step - 1, z2)
        rect(x1, z, x2, zz, {'building': 'retail', 'building:levels': str(random.choice(levels)),
                             'building:colour': random.choice(PASTEL), 'roof:colour': '#b5541b',
                             'roof:shape': 'gabled'})
        z = zz + 1

for z1, z2 in ((103, 189), (201, 299)):
    shop_row(111, 137, z1, z2)      # facing Jalan Tun H.S. Lee
    shop_row(142, 169, z1, z2)      # facing Jalan Petaling (west side)
    shop_row(181, 207, z1, z2)      # facing Jalan Petaling (east side)
    shop_row(212, 239, z1, z2)      # facing Jalan Sultan
for x1, x2 in ((111, 137), (142, 172), (178, 207), (212, 239)):
    shop_row(x1, x2, 3, 91, levels=(3, 4, 5), step=8)
shop_row(30, 60, 103, 299, levels=(2, 3))
shop_row(68, 98, 156, 198, levels=(2, 3))
shop_row(68, 98, 252, 299, levels=(2, 3))
shop_row(250, 259, 3, 299, levels=(3, 4), step=8)

# ---- night market details (block list; y is height above the ground) ----
blocks = []
def put(x, y, z, b): blocks.append(f'{x} {y} {z} {b}')
def fill(x1, y1, z1, x2, y2, z2, b):
    for x in range(min(x1, x2), max(x1, x2) + 1):
        for y in range(min(y1, y2), max(y1, y2) + 1):
            for z in range(min(z1, z2), max(z1, z2) + 1):
                put(x, y, z, b)

S1, S2 = 104, 298           # covered market section of Jalan Petaling
CROSS = range(187, 204)     # Jalan Hang Lekir crossing: no stalls or canopy
WEST, EAST = 170, 180       # street faces between the shophouse rows

# paving
fill(WEST, 0, S1 - 6, EAST, 0, S2 + 1, 'polished_andesite')
for z in range(S1 - 6, S2 + 2, 3):
    put(175, 0, z, 'smooth_stone')

# green canopy on columns, broken at the crossing
for z in range(S1 + 1, S2):
    if z in CROSS:
        continue
    fill(WEST, 10, z, EAST, 10, z, 'lime_stained_glass')
for z in range(S1 + 2, S2, 12):
    if z in CROSS:
        continue
    for x in (WEST, EAST):
        fill(x, 1, z, x, 9, z, 'green_terracotta')

# lantern lines across the street
for z in range(S1 + 4, S2 - 2, 4):
    if z in CROSS:
        continue
    fill(WEST + 1, 9, z, EAST - 1, 9, z, 'chain[axis=x]')
    for x in (172, 175, 178):
        put(x, 8, z, 'red_wool')
        put(x, 7, z, 'lantern[hanging=true]')

# market stalls in two rows, walkway in the middle
CANOPY = ['red_wool', 'white_wool', 'blue_wool', 'yellow_wool', 'orange_wool', 'lime_wool']
GOODS = ['barrel', 'oak_planks', 'melon', 'pumpkin', 'hay_block', 'oak_planks']
def stall(x1, x2, z1, front_x):
    z2 = z1 + 3
    roof = random.choice(CANOPY)
    for x in (x1, x2):
        for z in (z1, z2):
            fill(x, 1, z, x, 3, z, 'oak_fence')
    fill(x1, 4, z1, x2, 4, z2, roof)
    for z in range(z1, z2 + 1):
        put(front_x, 1, z, random.choice(GOODS))
    put(front_x, 2, z1 + 1, 'lantern[hanging=false]')
z = S1 + 4
while z + 3 < S2 - 2:
    if not any(zz in CROSS for zz in range(z, z + 4)):
        stall(171, 173, z, 173)
        stall(177, 179, z, 177)
    z += 5

# paifang gates: north entrance, both sides of the crossing, south end
def gate(zg):
    for x in (168, 169, 181, 182):
        put(x, 1, zg, 'stone_bricks')
        fill(x, 2, zg, x, 8, zg, 'red_concrete')
    fill(168, 8, zg, 182, 8, zg, 'red_concrete')
    fill(171, 9, zg, 179, 9, zg, 'red_concrete')
    fill(173, 9, zg, 177, 9, zg, 'gold_block')
    fill(166, 10, zg, 184, 10, zg, 'green_terracotta')
    fill(166, 10, zg - 1, 184, 10, zg + 1, 'green_terracotta')
    fill(168, 11, zg, 182, 11, zg, 'green_terracotta')
    for x in (165, 185):
        put(x, 11, zg, 'green_terracotta')      # upturned eave tips
    fill(170, 12, zg, 180, 12, zg, 'red_terracotta')
    for x in (169, 181):
        put(x, 12, zg, 'gold_block')
    for x in (171, 175, 179):
        put(x, 7, zg, 'lantern[hanging=true]')
for zg in (S1, 186, 204, S2):
    gate(zg)

# Sri Mahamariamman Temple gopuram: a tapering tower of colourful tiers facing the road
GOPURAM = ['yellow_terracotta', 'orange_terracotta', 'cyan_terracotta', 'lime_concrete', 'white_concrete',
           'light_blue_concrete', 'pink_concrete', 'red_terracotta', 'yellow_concrete', 'green_terracotta']
fill(90, 1, 214, 99, 6, 236, 'white_concrete')            # base storey
for i in range(7):                                       # seven tiers, each 3 high
    x1, x2, z1, z2, y = 91 + i, 99 - i // 2, 215 + i, 235 - i, 7 + 3 * i
    if x1 >= x2 or z1 >= z2:
        break
    fill(x1, y, z1, x2, y + 2, z2, 'white_concrete')
    for zz in range(z1, z2 + 1):                         # painted figures on the road side
        for yy in range(y, y + 3):
            put(x2, yy, zz, random.choice(GOPURAM))
    fill(x1, y + 2, z1, x2, y + 2, z2, 'orange_terracotta')
top = 7 + 3 * 7
fill(93, top, 220, 96, top, 230, 'red_terracotta')       # barrel roof
fill(94, top + 1, 220, 95, top + 1, 230, 'gold_block')
for z in (220, 225, 230):
    put(95, top + 2, z, 'gold_block')                    # finials
fill(99, 1, 223, 99, 5, 227, 'air')                      # entrance through the tower
fill(100, 0, 222, 103, 0, 228, 'polished_andesite')
for z in (222, 228):
    fill(99, 1, z, 99, 6, z, 'yellow_terracotta')

# Guan Di Temple: lanterns and a gold sign over the door facing the road
fill(99, 5, 130, 99, 5, 138, 'gold_block')
for z in (129, 133, 135, 139):
    put(100, 4, z, 'lantern[hanging=true]')
    put(100, 5, z, 'red_wool')

# lamp posts along the car streets
for z in range(6, 296, 16):
    for x in (101, 109):
        fill(x, 1, z, x, 4, z, 'dark_oak_fence')
        put(x, 5, z, 'lantern[hanging=false]')
for x in range(30, 256, 16):
    for z in (93, 101):
        if 100 <= x <= 110 or 240 <= x <= 250 or 166 <= x <= 184:
            continue
        fill(x, 1, z, x, 4, z, 'dark_oak_fence')
        put(x, 5, z, 'lantern[hanging=false]')

# a string of lanterns along Jalan Hang Lekir too
for x in range(112, 240, 3):
    if 166 <= x <= 184:
        continue
    put(x, 7, 195, 'red_wool')
    put(x, 6, 195, 'lantern[hanging=true]')

# ---- write files and run Arnis ----
def write_osm(path):
    with open(path, 'w', encoding='utf-8') as f:
        f.write('<?xml version="1.0" encoding="UTF-8"?>\n<osm version="0.6" generator="petaling-street build.py">\n')
        f.write(f'<bounds minlat="{MIN_LAT}" minlon="{MIN_LNG}" maxlat="{MAX_LAT}" maxlon="{MAX_LNG}"/>\n')
        esc = lambda s: s.replace('&', '&amp;').replace('"', '&quot;').replace('<', '&lt;')
        for i, lat, lng, tags in nodes:
            if tags:
                f.write(f'<node id="{i}" lat="{lat:.8f}" lon="{lng:.8f}">')
                f.write(''.join(f'<tag k="{esc(k)}" v="{esc(v)}"/>' for k, v in tags.items()))
                f.write('</node>\n')
            else:
                f.write(f'<node id="{i}" lat="{lat:.8f}" lon="{lng:.8f}"/>\n')
        for w, (ids, tags) in enumerate(ways, start=1):
            f.write(f'<way id="{w}">' + ''.join(f'<nd ref="{r}"/>' for r in ids))
            f.write(''.join(f'<tag k="{esc(k)}" v="{esc(v)}"/>' for k, v in tags.items()))
            f.write('</way>\n')
        f.write('</osm>\n')

def main():
    arnis, out = sys.argv[1], os.path.abspath(sys.argv[2])
    work = os.path.join(out, 'work')
    os.makedirs(work, exist_ok=True)
    osm, extra = os.path.join(work, 'petaling.osm'), os.path.join(work, 'extra.txt')
    write_osm(osm)
    with open(extra, 'w') as f:
        f.write('\n'.join(blocks) + '\n')
    print(f'{len(nodes)} nodes, {len(ways)} ways, {len(blocks)} extra blocks')
    gen = os.path.join(work, 'gen')
    shutil.rmtree(gen, ignore_errors=True)
    os.makedirs(gen)
    slat, slng = ll(175, S1 - 10)   # spawn just outside the north gate
    subprocess.run([arnis, '--file', osm, '--bbox', f'{MIN_LAT},{MIN_LNG},{MAX_LAT},{MAX_LNG}',
                    '--mode', 'geo-only', '--overture', 'false', '--christmas', 'off',
                    '--canopy-height', 'false', '--world-time', '14000',
                    '--spawn-lat', str(slat), '--spawn-lng', str(slng),
                    '--bedrock', '--map-preview', '--output-dir', gen],
                   check=True, env=dict(os.environ, ARNIS_EXTRA_BLOCKS=extra))
    src = next(os.path.join(gen, n) for n in os.listdir(gen) if n.endswith('.mcworld'))
    dst = os.path.join(out, 'Petaling Street.mcworld')
    with zipfile.ZipFile(src) as zi, zipfile.ZipFile(dst, 'w', zipfile.ZIP_DEFLATED) as zo:
        for item in zi.infolist():
            data = zi.read(item.filename)
            if item.filename == 'levelname.txt':
                data = '茨厂街 Petaling Street'.encode('utf-8')
            zo.writestr(item, data)
    print('wrote', dst, os.path.getsize(dst), 'bytes')

if __name__ == '__main__':
    main()
