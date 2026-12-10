#!/usr/bin/env python3
"""直隶总督署, large and detailed (about 4 blocks per metre).

Usage: python3 plan.py --blocks <file>               write only the block list
       python3 plan.py <arnis-binary> <output-dir>   build the Bedrock world (ALSO_JAVA=1 for a Java copy)
"""
import os, sys, random, shutil, subprocess, zipfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from parts import *
from more import *

W, H = 800, 1150
MIN_LAT, MIN_LNG = 38.8560, 115.4740
MAX_LAT = MIN_LAT + H / 111320.0
MAX_LNG = MIN_LNG + W / 86700.0
def ll(x, z):
    return (MIN_LAT + (1 - z / H) * (MAX_LAT - MIN_LAT), MIN_LNG + x / W * (MAX_LNG - MIN_LNG))

AX = 400
CW, CE = 262, 538                 # the central route
OUT_W, OUT_E, OUT_N, OUT_S = 42, 758, 12, 1032
rnd = random.Random(1730)

# ---------------------------------------------------------------- ground
def pave(x1, z1, x2, z2):
    for x in range(x1, x2 + 1):
        for z in range(z1, z2 + 1):
            if x % 8 == 0 or z % 8 == 0: b = 'stone_bricks'
            elif rnd.random() < 0.1: b = 'andesite'
            else: b = 'polished_andesite' if ((x // 2 + z // 2) % 2) else 'stone_bricks'
            put(x, 0, z, b)
pave(OUT_W, OUT_N, OUT_E, OUT_S)
# the street
for x in range(0, W):
    for z in range(1046, 1112):
        put(x, 0, z, 'stone_bricks' if (x + z) % 5 else 'cobblestone')
    for z in range(1072, 1086):
        put(x, 0, z, 'polished_andesite' if (x // 3 + z // 3) % 2 else 'smooth_stone')
# the axis walk (甬路): raised, with a border
for z in range(OUT_N + 180, 1112):
    for x in range(AX - 9, AX + 10):
        put(x, 0, z, 'smooth_stone' if abs(x - AX) < 8 else 'polished_andesite')
        if abs(x - AX) == 9: put(x, 1, z, 'smooth_stone_slab[type=bottom]')

# ---------------------------------------------------------------- walls
wall(OUT_W, OUT_N, OUT_E, OUT_N, 18)
wall(OUT_W, OUT_N, OUT_W, OUT_S, 18)
wall(OUT_E, OUT_N, OUT_E, OUT_S, 18)
wall(OUT_W, OUT_S, OUT_E, OUT_S, 18, gaps=[(AX - 46, AX + 46)])
for x in (CW, CE):                                   # central route walls
    wall(x, OUT_N + 3, x, OUT_S - 3, 16, gaps=[(964, 972), (600, 608), (300, 308)])
for x in (CW - 14, CE + 14):                         # the other side of the lanes (更道)
    wall(x, OUT_N + 3, x, OUT_S - 3, 16, gaps=[(980, 988), (720, 728), (420, 428), (130, 138)])
for x in list(range(CW - 12, CW - 1)) + list(range(CE + 2, CE + 13)):
    for z in range(OUT_N + 2, OUT_S - 1):
        put(x, 0, z, 'stone_bricks' if (x + z) % 3 else 'cobblestone')

# ---------------------------------------------------------------- the street front
screen_wall(AX, 1118, w=150, h=30, t=6)
lion(AX - 34, 1058, 'south', male=True); lion(AX + 34, 1058, 'south', male=False)
flagpole(AX - 70, 1062); flagpole(AX + 70, 1062)
def yuanmen(x, z1, z2, H=30):
    """辕门: a single-bay wooden gate across the street (spanning z1..z2 at x)."""
    for z in (z1, z2):
        for dx, dz in ((0, 0), (1, 0), (-1, 0), (0, 1), (0, -1)):
            fill(x + dx, 1, z + dz, x + dx, H, z + dz, RED)
        fill(x - 4, 1, z - 2, x - 2, 7, z + 2, 'smooth_stone'); fill(x + 2, 1, z - 2, x + 4, 7, z + 2, 'smooth_stone')
    paint_beam(Frame('west', x, 0), z1 + 2, z2 - 2, [H - 6, H - 7], 0, phase=0)
    fill(x, H - 5, z1 + 2, x, H - 5, z2 - 2, RED)
    paint_beam(Frame('west', x, 0), z1 + 2, z2 - 2, [H - 3, H - 4], 0, phase=1)
    for z in range(z1 - 4, z2 + 5):
        for dx in range(-5, 6):
            y = H + 4 - abs(dx) // 2 + (1 if abs(dx) == 5 else 0)
            tube = z % 3 == 1
            if abs(dx) % 2:
                put(x + dx, y, z, f'{TUBE_SL if tube else TILE_SL}[type=bottom]')
            elif dx:
                put(x + dx, y, z, f'{TUBE_ST if tube else TILE_ST}[facing={"east" if dx < 0 else "west"},half=bottom]')
            else:
                put(x, y, z, TILE)
            if abs(dx) <= 4: fill(x + dx, H - 2, z, x + dx, y - 1, z, 'spruce_planks')
        for dx in (-1, 0, 1): fill(x + dx, H + 5, z, x + dx, H + 6, z, RIDGE)
    for z, s in ((z1 - 4, 1), (z2 + 4, -1)):
        fill(x - 1, H + 5, z, x + 1, H + 10, z, RIDGE)
        put(x, H + 11, z + s, RIDGE_DARK)
    for z in range(z1 + 2, z2 - 1):
        if (z - z1) % 3 == 0:
            put(x - 1, H - 1, z, 'spruce_stairs[facing=east,half=top]'); put(x + 1, H - 1, z, 'spruce_stairs[facing=west,half=top]')
    plaque(Frame('west', 0, 0), (z1 + z2) // 2, H - 9, -(x - 1), '辕门', px=10, field='blue_concrete')
    plaque(Frame('east', 0, 0), -((z1 + z2) // 2), H - 9, x + 1, '辕门', px=10, field='blue_concrete')
yuanmen(AX - 170, 1052, 1106)
yuanmen(AX + 170, 1052, 1106)
for x in range(30, W - 20, 26):                      # street lamps
    if abs(x - AX) < 120: continue
    for z in (1050, 1108):
        fill(x, 1, z, x, 6, z, 'dark_oak_fence'); put(x, 7, z, 'red_wool'); put(x, 8, z, 'lantern[hanging=false]')

# ---------------------------------------------------------------- 1. 大门
gate_hall('south', AX, 1044, [26, 40, 26], 24, 24, 4, '直隶总督部院', px=12)
# 八字墙 either side of the gate, splaying out to the street
for s in (-1, 1):
    for i in range(22):
        x = AX + s * (52 + i); z = 1032 + i // 2
        fill(x, 1, z, x, 6, z, WALL_LOW); fill(x, 7, z, x, 18, z, WALL_UP)
        put(x, 19, z, TILE); put(x, 20, z, RIDGE)
        if 4 < i < 18: put(x, 12, z + 1, 'chiseled_stone_bricks')
# 堂鼓 stands
for x in (AX - 30, AX + 30):
    fill(x, 1, 1052, x, 4, 1052, 'dark_oak_fence')
    fill(x - 1, 5, 1051, x + 1, 7, 1053, 'red_wool'); put(x, 6, 1050, 'white_wool')

# ---------------------------------------------------------------- 大门院
for z in (984, 1012):
    tree(AX - 50, z, 'locust'); tree(AX + 50, z, 'locust')
for x in (AX - 100, AX + 100):
    tree(x, 990, 'cypress')

# ---------------------------------------------------------------- 2. 仪门 and its 角门
gate_hall('south', AX, 930, [24, 32, 24], 20, 22, 3, '威抚畿疆', px=12)
wall(CW + 2, 920, AX - 42, 920, 16, gaps=[(AX - 109, AX - 91)])
wall(AX + 42, 920, CE - 2, 920, 16, gaps=[(AX + 91, AX + 109)])
flower_gate('south', AX - 100, 924, w=20, H=15)
flower_gate('south', AX + 100, 924, w=20, H=15)

# ---------------------------------------------------------------- 3. 大堂院: 戒石坊, 六科房, old cypresses
archway(AX, 822, mid=38, side=24, hm=38, hs=30, text='公生明', back_text='尔俸尔禄', px=12)
hall('east', 830, 300, [16] * 7, 28, 18, 2, 7, eave=7, plaque_text=None, lanterns=2)
hall('west', 830, 500, [16] * 7, 28, 18, 2, 7, eave=7, plaque_text=None, lanterns=2)
for z in (790, 862):
    tree(AX - 46, z, 'cypress', 34); tree(AX + 46, z, 'cypress', 34)
for x in (AX - 24, AX + 24):                         # bronze vats
    for z in (770, 892):
        fill(x - 1, 1, z - 1, x + 1, 1, z + 1, 'smooth_stone'); put(x, 2, z, 'cauldron')
        put(x - 1, 2, z, 'cauldron'); put(x + 1, 2, z, 'cauldron')

# ---------------------------------------------------------------- 4. 大堂
F, R, _ = hall('south', AX, 718, [20, 22, 28, 22, 20], 48, 28, 6, 12, eave=10, apron=22, rail=True,
               side_steps=True, plaque_text='恪恭首牧', plaque_px=14, lanterns=3, throne=True, back_door=True)
# 肃静 / 回避 boards and weapon racks inside, either side of the dais
for u, txt in ((26, '肃静'), (34, '回避'), (78, '回避'), (86, '肃静')):
    F.fill(u, 7, 22, u, 12, 22, WOOD)
    plaque(F, u, 25, 22, txt, px=8, field=RED, ink='black_concrete', frame=GOLD, outer=WOOD, vertical=True)
for u in range(20, 30, 2):
    F.fill(u, 7, 30, u, 16, 30, 'dark_oak_fence'); F.put(u, 17, 30, 'iron_bars')
for u in range(82, 92, 2):
    F.fill(u, 7, 30, u, 16, 30, 'dark_oak_fence'); F.put(u, 17, 30, 'iron_bars')
wall(CW + 2, 694, AX - 58, 694, 16)
wall(AX + 58, 694, CE - 2, 694, 16)

# ---------------------------------------------------------------- 5. 二堂院 and 二堂 (退思堂)
hall('east', 616, 296, [16, 20, 16], 26, 18, 2, 7, eave=7, plaque_text='议事厅', plaque_px=9, lanterns=2)
hall('west', 616, 504, [16, 20, 16], 26, 18, 2, 7, eave=7, plaque_text='启事厅', plaque_px=9, lanterns=2)
for z in (600, 640):
    tree(AX - 40, z, 'locust')
    tree(AX + 40, z, 'locust')
hall('south', AX, 556, [18, 20, 26, 20, 18], 44, 26, 5, 11, eave=10, apron=8, plaque_text='退思堂',
     plaque_px=14, lanterns=3, throne=True, back_door=True)
wall(CW + 2, 532, AX - 53, 532, 16)
wall(AX + 53, 532, CE - 2, 532, 16)

# ---------------------------------------------------------------- 6. 内宅门
wall(CW + 2, 484, CE - 2, 484, 18, gaps=[(AX - 11, AX + 11)])
flower_gate('south', AX, 490, w=24, H=18)

# ---------------------------------------------------------------- 7. 官邸 with its side houses
for front, line in (('east', 292), ('west', 508)):
    hall(front, 437, line, [14, 18, 14], 24, 16, 2, 6, eave=7, lanterns=2)
hall('south', AX, 380, [16, 18, 24, 18, 16], 40, 24, 4, 10, eave=9, apron=6, lanterns=3, back_door=True)
wall(CW + 2, 360, AX - 48, 360, 16); wall(AX + 48, 360, CE - 2, 360, 16)
for x in (AX - 36, AX + 36):
    tree(x, 450, 'locust')

# ---------------------------------------------------------------- 8. 上房 with its side houses
for front, line in (('east', 292), ('west', 508)):
    hall(front, 292, line, [14, 18, 14], 24, 16, 2, 6, eave=7, lanterns=2)
hall('south', AX, 240, [16, 18, 24, 18, 16], 40, 24, 4, 10, eave=9, apron=6, lanterns=3, back_door=True)
wall(CW + 2, 220, AX - 48, 220, 16); wall(AX + 48, 220, CE - 2, 220, 16)
for x in (AX - 36, AX + 36):
    tree(x, 300, 'locust')
for (x, z) in ((AX - 20, 270), (AX + 20, 270), (AX - 20, 410), (AX + 20, 410)):
    fill(x - 1, 1, z - 1, x + 1, 1, z + 1, 'smooth_stone'); put(x, 2, z, 'flower_pot')

# ---------------------------------------------------------------- 9. the rear garden
for x in range(CW + 2, CE - 1):
    for z in range(OUT_N + 3, 196):
        put(x, 0, z, 'grass_block')
pond(290, 40, 372, 130, seed=1)
pond(430, 30, 520, 100, seed=2)
bridge([(292, 92), (312, 92), (312, 70), (336, 70), (336, 104), (370, 104)])
pavilion(AX, 150, r=9, H=15)
pavilion(475, 130, r=7, H=12, eight=True)
hall('north', 331, 132, [12, 16, 12], 18, 15, 1, 5, eave=6, plaque_text='水榭', plaque_px=9, lanterns=2,
     skirt=3)                                                  # waterside hall facing the pond
rockery(300, 170, 14, 10, 18, seed=3); rockery(510, 60, 9, 8, 14, seed=4)
for (x, z) in ((280, 30), (520, 160), (380, 30), (440, 175), (285, 186), (520, 186)):
    tree(x, z, rnd.choice(['locust', 'cypress']))
for x in range(CW + 4, CE - 3):                       # hedges along the garden walls
    for y in (1, 2): put(x, y, OUT_N + 5, 'azalea_leaves')
FLOWERS = ['poppy', 'red_tulip', 'pink_tulip', 'allium', 'oxeye_daisy', 'cornflower', 'azure_bluet', 'dandelion']
for _ in range(2500):
    x, z = rnd.randint(CW + 3, CE - 3), rnd.randint(OUT_N + 6, 194)
    if get(x, 0, z) == 'grass_block' and get(x, 1, z) is None:
        put(x, 1, z, rnd.choice(FLOWERS) if rnd.random() < 0.3 else rnd.choice(['short_grass', 'fern']))

# ---------------------------------------------------------------- east and west routes
def court(x1, x2, z1, z2, kind='house', seed=0):
    cx = (x1 + x2) // 2
    wall(x1, z2, x2, z2, 16, gaps=[(cx - 9, cx + 9)])
    flower_gate('north', cx, z2 - 6, w=20, H=15)
    r = random.Random(seed)
    if kind == 'garden':
        for x in range(x1 + 2, x2 - 1):
            for z in range(z1 + 2, z2 - 1):
                put(x, 0, z, 'grass_block')
        pond(x1 + 20, z1 + 20, x2 - 60, z2 - 50, seed=seed)
        pavilion(x2 - 36, z2 - 40, r=7, H=12)
        rockery(x1 + 30, z2 - 26, 12, 9, 16, seed=seed)
        tree(x2 - 30, z1 + 24, 'locust'); tree(x1 + 16, z2 - 60, 'cypress')
        for _ in range(500):
            x, z = r.randint(x1 + 3, x2 - 3), r.randint(z1 + 3, z2 - 3)
            if get(x, 0, z) == 'grass_block' and get(x, 1, z) is None:
                put(x, 1, z, r.choice(FLOWERS) if r.random() < 0.35 else 'short_grass')
        return
    hall('south', cx, z1 + 52, [16, 20, 16], 28, 18, 2, 7, eave=7, lanterns=2)
    zc = (z1 + 64 + z2) // 2
    hall('east', zc, x1 + 34, [14, 16, 14], 22, 15, 2, 6, eave=6, lanterns=0)
    hall('west', zc, x2 - 34, [14, 16, 14], 22, 15, 2, 6, eave=6, lanterns=0)
    tree(cx - 24, z2 - 22, 'locust'); tree(cx + 24, z2 - 22, r.choice(['locust', 'cypress']))
    for x in (cx - 8, cx + 8):
        fill(x - 1, 1, z1 + 68, x + 1, 1, z1 + 70, 'smooth_stone'); put(x, 2, z1 + 69, 'cauldron')
    for z in range(z1 + 62, z2):
        for x in range(cx - 3, cx + 4):
            put(x, 0, z, 'smooth_stone' if abs(x - cx) < 3 else 'polished_andesite')

for side, (x1, x2) in enumerate(((OUT_W + 2, CW - 16), (CE + 16, OUT_E - 2))):
    zs = [(OUT_N + 2, 210), (212, 410), (412, 610), (612, 810), (812, 1018)]
    for i, (z1, z2) in enumerate(zs):
        kind = 'garden' if (side == 0 and i == 1) or (side == 1 and i == 3) else 'house'
        court(x1, x2, z1, z2, kind, seed=side * 10 + i)

# ---------------------------------------------------------------- night lights
def free(x1, z1, x2, z2, y2=9):
    for x in range(x1, x2 + 1):
        for z in range(z1, z2 + 1):
            if get(x, 0, z) in (None, 'water') or str(get(x, 0, z)).startswith('water'): return False
            for y in range(1, y2 + 1):
                b = get(x, y, z)
                if b is not None and b not in FLOWERS and b not in ('short_grass', 'fern'): return False
    return True

def stone_lamp(x, z):
    """石灯: a stone lantern with a glowing chamber; only where there is room."""
    if not free(x - 2, z - 2, x + 2, z + 2): return False
    for dx in (-1, 0, 1):
        for dz in (-1, 0, 1):
            for y in range(1, 9): B.pop((x + dx, y, z + dz), None)
    fill(x - 1, 1, z - 1, x + 1, 1, z + 1, 'stone_bricks')
    fill(x, 2, z, x, 3, z, 'stone_brick_wall')
    fill(x - 1, 4, z - 1, x + 1, 4, z + 1, 'smooth_stone_slab[type=top]')
    for dx, dz in ((-1, -1), (1, -1), (-1, 1), (1, 1)): put(x + dx, 5, z + dz, 'stone_brick_wall')
    put(x, 5, z, 'shroomlight')
    fill(x - 1, 6, z - 1, x + 1, 6, z + 1, 'deepslate_tile_slab[type=bottom]')
    put(x, 6, z, 'deepslate_tiles'); put(x, 7, z, 'stone_brick_wall')
    return True

def hang(cx, cz, ytop):
    lantern(Frame('south', 0, 0), cx, ytop, cz)

n_lamps = 0
for z in range(200, 1041, 22):                              # along the axis walk
    for x in (AX - 13, AX + 13):
        n_lamps += stone_lamp(x, z)
for z in range(40, 1010, 36):                               # down the lanes (更道)
    for x in (CW - 7, CE + 7):
        n_lamps += stone_lamp(x, z)
for side, (x1, x2) in enumerate(((OUT_W + 2, CW - 16), (CE + 16, OUT_E - 2))):
    cx = (x1 + x2) // 2
    for z in range(OUT_N + 10, 1018, 18):                   # the paths of the side courts
        for x in (cx - 7, cx + 7):
            n_lamps += stone_lamp(x, z)
for x in range(AX - 110, AX + 111, 22):                    # the street in front of the gate
    for z in (1052, 1106):
        n_lamps += stone_lamp(x, z)
for x, z in ((AX - 16, 1060), (AX + 16, 1060), (AX - 16, 1072), (AX + 16, 1072), (AX - 50, 1070), (AX + 50, 1070),
             (AX - 16, 1090), (AX + 16, 1090), (AX - 90, 1060), (AX + 90, 1060)):
    n_lamps += stone_lamp(x, z)
lr = random.Random(77)
def scatter(x1, z1, x2, z2, n):
    global n_lamps
    for _ in range(n * 30):
        if n <= 0: break
        x, z = lr.randint(x1, x2), lr.randint(z1, z2)
        if get(x, 0, z) == 'grass_block' and stone_lamp(x, z): n -= 1; n_lamps += 1
scatter(CW + 6, OUT_N + 10, CE - 6, 192, 28)                # the rear garden
scatter(OUT_W + 6, 216, CW - 22, 406, 10)                   # the west garden court
scatter(CE + 22, 616, OUT_E - 6, 806, 10)                   # the east garden court
# lanterns in the pavilions
hang(AX, 150, 18); hang(475, 130, 15)
hang(CW - 16 - 36, 410 - 40, 15)                            # west garden court pavilion (x2 - 36, z2 - 40)
hang(OUT_E - 2 - 36, 810 - 40, 15)
print('stone lamps:', n_lamps, file=sys.stderr)

# ---------------------------------------------------------------- output
def write_blocks(path):
    with open(path, 'w') as f:
        for (x, y, z), b in B.items():
            if 0 <= x < W and 0 <= z < H:
                f.write(f'{x} {y} {z} {b}\n')

def write_osm(path):
    with open(path, 'w', encoding='utf-8') as f:
        f.write('<?xml version="1.0" encoding="UTF-8"?>\n<osm version="0.6" generator="zhili-yamen xl">\n')
        f.write(f'<bounds minlat="{MIN_LAT}" minlon="{MIN_LNG}" maxlat="{MAX_LAT}" maxlon="{MAX_LNG}"/>\n</osm>\n')

def main():
    if sys.argv[1] == '--blocks':
        write_blocks(sys.argv[2]); print(len(B), 'blocks'); return
    arnis, out = sys.argv[1], os.path.abspath(sys.argv[2])
    work = os.path.join(out, 'work'); os.makedirs(work, exist_ok=True)
    osm, extra = os.path.join(work, 'yamen.osm'), os.path.join(work, 'extra.txt')
    write_osm(osm); write_blocks(extra)
    print(f'{len(B)} blocks')
    editions = [['--bedrock']] + ([[]] if os.environ.get('ALSO_JAVA') else [])
    for ed in editions:
        gen = os.path.join(work, 'gen-bedrock' if ed else 'gen-java')
        shutil.rmtree(gen, ignore_errors=True); os.makedirs(gen)
        slat, slng = ll(AX, 1090)
        subprocess.run([arnis, '--file', osm, '--bbox', f'{MIN_LAT},{MIN_LNG},{MAX_LAT},{MAX_LNG}',
                        '--mode', 'geo-only', '--overture', 'false', '--christmas', 'off',
                        '--canopy-height', 'false', '--world-time', '6000',
                        '--spawn-lat', str(slat), '--spawn-lng', str(slng), *ed, '--output-dir', gen],
                       check=True, env=dict(os.environ, ARNIS_EXTRA_BLOCKS=extra, ARNIS_STREAM_TO_DISK='0'))
    gen = os.path.join(work, 'gen-bedrock')
    src = next(os.path.join(gen, n) for n in os.listdir(gen) if n.endswith('.mcworld'))
    for fname, title, night in (('直隶总督署 XL.mcworld', "直隶总督署 Zhili Governor-General's Office (XL)", False),
                                ('直隶总督署 XL 夜景.mcworld', '直隶总督署 夜景 Zhili Yamen at Night', True)):
        dst = os.path.join(out, fname)
        with zipfile.ZipFile(src) as zi, zipfile.ZipFile(dst, 'w', zipfile.ZIP_DEFLATED) as zo:
            for item in zi.infolist():
                data = zi.read(item.filename)
                if item.filename == 'levelname.txt':
                    data = title.encode('utf-8')
                if item.filename.split('/')[-1] in ('level.dat', 'level.dat_old'):
                    data = level_dat(data, title, night)
                zo.writestr(item, data)
        print('wrote', dst, os.path.getsize(dst), 'bytes')

def level_dat(data, title, night):
    """Patch Bedrock's level.dat in place (8-byte header, little-endian NBT): the name, and for
    the night world the time (14500, early night) with the daylight cycle off."""
    import struct
    def tag(t, name): return bytes([t]) + struct.pack('<H', len(name)) + name.encode()
    if night:
        k = data.index(tag(4, 'Time')) + 7
        data = data[:k] + struct.pack('<q', 14500) + data[k + 8:]
        k = data.index(tag(1, 'dodaylightcycle')) + 18
        data = data[:k] + b'\x00' + data[k + 1:]
    k = data.index(tag(8, 'LevelName')); j = k + 12
    n = struct.unpack('<H', data[j:j + 2])[0]
    nb = title.encode()
    data = data[:j] + struct.pack('<H', len(nb)) + nb + data[j + 2 + n:]
    return data[:4] + struct.pack('<i', len(data) - 8) + data[8:]

if __name__ == '__main__':
    main()
