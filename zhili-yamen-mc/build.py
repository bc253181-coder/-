#!/usr/bin/env python3
"""直隶总督署 (Zhili Governor-General's Office, Baoding) as a Minecraft Bedrock world.

A free interpretation of the Qing yamen at about 1.5 blocks per metre: the central
axis (screen wall, flagpoles, 大门, 仪门, 戒石坊, 大堂, 二堂, 内宅门, 官邸, 上房 and
a rear garden) with east and west courtyard routes. Proportions and details follow
the usual Qing official style (hard-gable 硬山 halls, grey tile roofs, red columns,
blue-green painted beams); sizes are not surveyed.

The world is generated with Arnis (https://github.com/louis-e/arnis) from an
empty OSM file; every building is a hand-placed block list that the local
extra-blocks patch (env ARNIS_EXTRA_BLOCKS) stamps into the world.

Usage: python3 build.py <arnis-binary> <output-dir>     (writes the .mcworld)
       python3 build.py --blocks <file>                 (only the block list)
"""
import os, random, subprocess, sys, zipfile, shutil, json

# ---- grid <-> lat/lon (Arnis "local" projection is linear over the bbox) ----
MIN_LAT, MIN_LNG = 38.8560, 115.4740
W, H = 300, 420                       # blocks: x east, z south
MAX_LAT = MIN_LAT + H / 111320.0
MAX_LNG = MIN_LNG + W / 86700.0        # metres per degree of longitude at 38.86° N

def ll(x, z):
    return (MIN_LAT + (1 - z / H) * (MAX_LAT - MIN_LAT), MIN_LNG + x / W * (MAX_LNG - MIN_LNG))

random.seed(1730)                      # the office was built in 1730
B = {}                                 # (x, y, z) -> block; y is the height above ground
def put(x, y, z, b): B[(x, y, z)] = b
def fill(x1, y1, z1, x2, y2, z2, b):
    for x in range(min(x1, x2), max(x1, x2) + 1):
        for y in range(min(y1, y2), max(y1, y2) + 1):
            for z in range(min(z1, z2), max(z1, z2) + 1):
                B[(x, y, z)] = b

OPP = {'north': 'south', 'south': 'north', 'east': 'west', 'west': 'east'}

# ---- materials ----
TILE, TILE_ST, TILE_SL = 'deepslate_tiles', 'deepslate_tile_stairs', 'deepslate_tile_slab'
RIDGE, RIDGE_ST = 'polished_blackstone_bricks', 'polished_blackstone_brick_stairs'
BRICK, BASE, PAVE = 'stone_bricks', 'deepslate_bricks', 'polished_andesite'
COLUMN, BEAM_A, BEAM_B = 'red_concrete', 'cyan_terracotta', 'light_blue_terracotta'
WOOD, LATTICE, CEIL = 'dark_oak_planks', 'dark_oak_fence', 'spruce_planks'

# ---------------------------------------------------------------------------
# A hall in local coordinates: u runs along the ridge (0..span), v from the back
# wall (0) to the front columns (D-1); `front` is the side it faces.
# ---------------------------------------------------------------------------
class Frame:
    def __init__(self, front, x0, z0, span, D):
        self.f, self.x0, self.z0, self.span, self.D = front, x0, z0, span, D
    def xz(self, u, v):
        f, s, D = self.f, self.span, self.D
        if f == 'south': return self.x0 + u, self.z0 + v
        if f == 'north': return self.x0 + (s - u), self.z0 + (D - 1 - v)
        if f == 'east':  return self.x0 + v, self.z0 + u
        return self.x0 + (D - 1 - v), self.z0 + u          # west
    def put(self, u, y, v, b):
        x, z = self.xz(u, v); put(x, y, z, b)
    def fill(self, u1, y1, v1, u2, y2, v2, b):
        for u in range(min(u1, u2), max(u1, u2) + 1):
            for v in range(min(v1, v2), max(v1, v2) + 1):
                for y in range(min(y1, y2), max(y1, y2) + 1):
                    self.put(u, y, v, b)
    @property
    def fwd(self): return self.f                     # direction of +v
    @property
    def back(self): return OPP[self.f]               # direction of -v

def frame_for(front, cx, line, span, D):
    """cx: centre along the ridge axis; line: the front edge (z for south/north halls, x for east/west)."""
    a = cx - span // 2
    if front == 'south': return Frame(front, a, line - (D - 1), span, D)
    if front == 'north': return Frame(front, a, line, span, D)
    if front == 'east':  return Frame(front, line - (D - 1), a, span, D)
    return Frame(front, line, a, span, D)

def roof(F, y_eave, overhang, curve, ridge_h=2, beasts=True):
    """Hard-gable roof over u 0..span, v -overhang..D-1+overhang. Rows climb in half blocks."""
    s, D = F.span, F.D
    v_lo, v_hi = -overhang, D - 1 + overhang
    n = v_hi - v_lo + 1
    half = n // 2
    S = 2 * y_eave + 1                                  # top surface of the eave row, in half blocks
    heights = []
    for k in range(half):
        heights.append(S)
        S += curve[min(k, len(curve) - 1)]
    rows = {}
    for k in range(half):
        rows[v_hi - k] = (heights[k], F.back)           # front slope climbs towards the back
        rows[v_lo + k] = (heights[k], F.fwd)            # back slope climbs towards the front
    Smax = heights[-1] if heights else S
    if n % 2:                                           # odd: a flat centre row under the ridge
        rows[v_lo + half] = (Smax + 2, None)
        vr = [v_lo + half]
    else:
        vr = [v_lo + half - 1, v_lo + half]
    for v in range(v_lo, v_hi + 1):
        Sv, facing = rows[v]
        if facing is None:
            y = Sv // 2 - 1; blk = TILE
        elif Sv % 2:
            y = (Sv - 1) // 2; blk = f'{TILE_SL}[type=bottom]'
        else:
            y = Sv // 2 - 1; blk = f'{TILE_ST}[facing={facing},half=bottom]'
        for u in range(0, s + 1):
            F.put(u, y, v, blk)
            if y - 1 >= y_eave:
                F.fill(u, y_eave, v, u, y - 1, v, TILE)
        # raised verge ridges (垂脊) along both gables
        for u in (0, s):
            F.fill(u, y_eave, v, u, y, v, TILE)
            F.put(u, y + 1, v, RIDGE)
    # main ridge (正脊) and the end ornaments (吻兽)
    yr0 = (max(rows[v][0] for v in vr) + 1) // 2        # first block above the roof surface
    for v in vr:
        F.fill(0, yr0 - 1, v, s, yr0 - 2 + ridge_h, v, RIDGE)
    top = yr0 - 2 + ridge_h
    if beasts:
        for v in vr:
            for u in (0, s):
                F.fill(u, top + 1, v, u, top + 2, v, RIDGE)
            F.put(1, top + 1, v, RIDGE_ST + f'[facing={dir_u(F, -1)},half=bottom]')
            F.put(s - 1, top + 1, v, RIDGE_ST + f'[facing={dir_u(F, +1)},half=bottom]')
        top += 2
    return top

def dir_u(F, sign):
    """World direction of +u (sign=1) or -u (sign=-1)."""
    d = {'south': 'east', 'north': 'west', 'east': 'south', 'west': 'south'}[F.f]
    return d if sign > 0 else OPP[d]

def hall(front, cx, line, bays, D, wh, pb=1, porch=2, apron=0, overhang=2,
         curve=(1, 1, 2, 1, 2, 2, 2, 2, 3), plaque=True, lanterns=True, steps=True,
         back_door=False, throne=False, windows='lattice'):
    span = sum(bays)
    F = frame_for(front, cx, line, span, D)
    vf = D - 1 - porch                                  # facade line
    # platform (台基) with an apron (月台) in front
    F.fill(-2, 0, -2, span + 2, pb, D + 1 + apron, BASE)
    F.fill(-2, pb, -2, span + 2, pb, D + 1 + apron, PAVE)
    F.fill(-2, pb, D + 1 + apron, span + 2, pb, D + 1 + apron, 'smooth_stone')
    if steps:
        c = span // 2; w = bays[len(bays) // 2] // 2
        for j in range(pb):
            v = D + 2 + apron + j
            F.fill(c - w, 0, v, c + w, pb - j - 1, v, BASE)
            F.fill(c - w, pb - j, v, c + w, pb - j, v, f'stone_brick_stairs[facing={F.back},half=bottom]')
            for u in (c - w - 1, c + w + 1):              # side curbs (垂带)
                F.fill(u, 0, v, u, pb - j, v, 'smooth_stone')
    y0 = pb + 1                                         # first block above the floor
    yt = pb + wh                                        # top of the walls
    # back wall and the two gables, full height into the roof
    F.fill(0, y0, 0, span, yt, 0, BRICK)
    F.fill(0, y0, 0, 0, yt, D - 1, BRICK)
    F.fill(span, y0, 0, span, yt, D - 1, BRICK)
    F.fill(0, y0, 0, span, y0, 0, BASE)
    for u in (0, span):
        F.fill(u, y0, 0, u, y0, D - 1, BASE)
        F.put(u, yt, D - 1, 'chiseled_stone_bricks')    # 墀头 at the gable ends
        F.put(u, yt - 1, D - 1, 'chiseled_stone_bricks')
    # columns: the porch row and the facade row
    xs = [0]
    for b in bays: xs.append(xs[-1] + b)
    for u in xs[1:-1]:
        F.fill(u, y0, D - 1, u, yt, D - 1, COLUMN)
        F.put(u, y0, D - 1, 'polished_andesite')        # column base (柱础)
    # facade: 隔扇 doors in the middle bay, 槛窗 windows in the others
    mid = len(bays) // 2
    for i, b in enumerate(bays):
        a, e = xs[i] + 1, xs[i + 1] - 1
        if a > e: continue
        F.fill(xs[i], y0, vf, xs[i], yt, vf, COLUMN)
        if i == mid:
            F.fill(a, y0, vf, e, yt - 2, vf, LATTICE)
            F.fill(a + 1, y0, vf, e - 1, yt - 3, vf, 'air')
            F.fill(a, yt - 1, vf, e, yt - 1, vf, WOOD)
        else:
            F.fill(a, y0, vf, e, y0 + 1, vf, BRICK)        # sill wall (槛墙)
            F.fill(a, y0 + 2, vf, e, yt - 2, vf, LATTICE if windows == 'lattice' else 'glass_pane')
            F.fill(a, yt - 1, vf, e, yt - 1, vf, WOOD)
        F.fill(a, yt, vf, e, yt, vf, BEAM_A)
    F.fill(span - 0, y0, vf, span, yt, vf, BRICK)
    # painted beams (额枋) over the porch columns, alternating blue and green
    for u in range(1, span):
        F.put(u, yt, D - 1, BEAM_A if (u // 2) % 2 == 0 else BEAM_B)
    for u in xs[1:-1]:
        F.put(u, yt, D - 1, 'gold_block' if pb >= 3 else BEAM_A)
    # bracket sets (斗拱) under the eave, front and back
    yb = yt + 1
    for u in range(0, span + 1):
        for v, out in ((D - 1, F.fwd), (0, F.back)):
            if u in (0, span):
                F.put(u, yb, v, BRICK)
            elif u % 2 == 0:
                F.put(u, yb, v, f'spruce_stairs[facing={OPP[out]},half=top]')
            else:
                F.put(u, yb, v, BEAM_B if v else BRICK)
        F.put(u, yb, D, f'spruce_stairs[facing={F.back},half=top]' if 0 < u < span else BRICK)
        F.put(u, yb, -1, f'spruce_stairs[facing={F.fwd},half=top]' if 0 < u < span else BRICK)
    # ceiling of the porch and the hall
    F.fill(1, yb, 1, span - 1, yb, D - 2, CEIL)
    # roof
    ytop = roof(F, yb + 1, overhang, curve)
    # plaque (匾额) over the middle bay
    if plaque:
        c = span // 2
        F.fill(c - 3, yt - 2, vf + 1, c + 3, yt, vf + 1, 'black_concrete')   # black board, gold words
        F.fill(c - 3, yt - 2, vf + 1, c - 3, yt, vf + 1, 'gold_block')
        F.fill(c + 3, yt - 2, vf + 1, c + 3, yt, vf + 1, 'gold_block')
        for u in (c - 2, c - 1, c + 1, c + 2) if span >= 26 else (c - 1, c + 1):
            F.put(u, yt - 1, vf + 1, 'gold_block')
    if lanterns:
        for i in range(len(bays)):
            u = (xs[i] + xs[i + 1]) // 2
            if i in (mid - 1, mid + 1) or len(bays) == 1:
                F.put(u, yt - 1, D - 1 - 1, 'chain')
                F.put(u, yt - 2, D - 1 - 1, 'red_wool')
                F.put(u, yt - 3, D - 1 - 1, 'lantern[hanging=true]')
    if back_door:
        c = span // 2
        F.fill(c - 1, y0, 0, c + 1, y0 + 3, 0, 'air')
    if throne:                                          # 暖阁: screen, desk and chair
        c = span // 2
        F.fill(c - 5, y0, 2, c + 5, y0 + 5, 2, 'red_concrete')
        F.fill(c - 4, y0 + 1, 2, c + 4, y0 + 4, 2, 'blue_terracotta')
        F.fill(c - 4, y0 + 2, 2, c + 4, y0 + 2, 2, 'cyan_terracotta')
        F.fill(c - 5, y0 + 6, 2, c + 5, y0 + 6, 2, 'gold_block')
        F.fill(c - 6, y0 - 1, 3, c + 6, y0 - 1, 8, 'spruce_planks')
        F.fill(c - 6, y0, 3, c + 6, y0, 8, 'red_carpet')
        F.put(c, y0, 4, f'dark_oak_stairs[facing={F.back},half=bottom]')
        F.fill(c - 2, y0, 6, c + 2, y0, 6, WOOD)
        F.fill(c - 2, y0 + 1, 6, c + 2, y0 + 1, 6, 'red_carpet')
        F.put(c - 2, y0 + 2, 6, 'lantern[hanging=false]')
        F.put(c + 2, y0 + 2, 6, 'lantern[hanging=false]')
    return F, ytop

# ---------------------------------------------------------------------------
# walls, gates, trees and the small things that make the courtyards
# ---------------------------------------------------------------------------
def wall(x1, z1, x2, z2, h=6, gaps=()):
    for x in range(min(x1, x2), max(x1, x2) + 1):
        for z in range(min(z1, z2), max(z1, z2) + 1):
            if any(g[0] <= (x if z1 == z2 else z) <= g[1] for g in gaps):
                continue
            fill(x, 1, z, x, 1, z, BASE)
            fill(x, 2, z, x, h, z, BRICK)
            put(x, h + 1, z, TILE)
            put(x, h + 2, z, RIDGE if (x + z) % 9 else 'polished_blackstone')
            if z1 == z2:
                put(x, h + 1, z - 1, f'{TILE_ST}[facing=south,half=bottom]')
                put(x, h + 1, z + 1, f'{TILE_ST}[facing=north,half=bottom]')
            else:
                put(x - 1, h + 1, z, f'{TILE_ST}[facing=east,half=bottom]')
                put(x + 1, h + 1, z, f'{TILE_ST}[facing=west,half=bottom]')

def flower_gate(front, cx, line, w=7, h=7):
    """垂花门: a small gate with hanging posts and a tiled roof."""
    span = w + 1
    F = frame_for(front, cx, line, span, 4)
    F.fill(-1, 0, -1, span + 1, 1, 4, BASE)
    F.fill(-1, 1, -1, span + 1, 1, 4, PAVE)
    for u in (0, span):
        F.fill(u, 2, 0, u, h, 0, COLUMN)
        F.fill(u, 2, 3, u, h - 1, 3, COLUMN)
        F.put(u, h - 1, 3, 'red_concrete')
        F.put(u, h - 2, 3, 'gold_block')                # the hanging lotus posts
    F.fill(1, h, 0, span - 1, h, 3, BEAM_A)
    F.fill(1, h - 1, 3, span - 1, h - 1, 3, BEAM_B)
    for u in range(1, span):
        F.put(u, h - 1, 0, 'spruce_stairs[facing=%s,half=top]' % F.back)
    F.fill(0, h + 1, 0, span, h + 1, 3, CEIL)
    roof(F, h + 2, 1, (1, 1, 2, 2), ridge_h=1, beasts=True)
    F.put(span // 2, h - 2, 2, 'lantern[hanging=true]')
    return F

def tree(x, z, kind='locust', h=None):
    if kind == 'cypress':                               # 古柏: tall dark cone
        h = h or random.randint(13, 17)
        fill(x, 1, z, x, h, z, 'spruce_log')
        for y in range(4, h + 2):
            r = max(0, min(3, (h + 2 - y) // 3))
            for dx in range(-r, r + 1):
                for dz in range(-r, r + 1):
                    if dx * dx + dz * dz <= r * r + 1 and (dx or dz or y > h):
                        if (x + dx, y, z + dz) not in B or B[(x + dx, y, z + dz)] == 'air':
                            put(x + dx, y, z + dz, 'spruce_leaves')
        put(x, h + 2, z, 'spruce_leaves')
    else:                                               # 国槐: broad round crown
        h = h or random.randint(6, 8)
        fill(x, 1, z, x, h, z, 'oak_log')
        for dx, dz in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            put(x + dx * 2, h - 1, z + dz * 2, 'oak_log')
        R = 4
        for dx in range(-R, R + 1):
            for dy in range(-2, 3):
                for dz in range(-R, R + 1):
                    d = dx * dx + dz * dz + (dy * 1.8) ** 2
                    if d <= R * R + 1 and random.random() > 0.08 and (dx or dz or dy > 0):
                        if (x + dx, h + dy + 1, z + dz) not in B:
                            put(x + dx, h + dy + 1, z + dz, 'oak_leaves')
    # planting bed
    fill(x - 1, 0, z - 1, x + 1, 0, z + 1, 'grass_block')
    for dx in (-2, 2):
        fill(x + dx, 1, z - 2, x + dx, 1, z + 2, 'stone_brick_slab[type=bottom]')
    for dz in (-2, 2):
        fill(x - 2, 1, z + dz, x + 2, 1, z + dz, 'stone_brick_slab[type=bottom]')

def vat(x, z):                                          # 太平缸: a bronze water vat on a stone base
    put(x, 1, z, 'polished_andesite'); put(x, 2, z, 'cauldron')

def lion(x, z, facing):                                 # 石狮
    fill(x - 1, 1, z - 1, x + 1, 2, z + 1, 'smooth_stone')
    fill(x - 1, 3, z - 1, x + 1, 3, z + 1, 'polished_andesite')
    fill(x, 4, z, x, 5, z, 'stone')
    put(x, 6, z, 'chiseled_stone_bricks')
    dx, dz = {'south': (0, 1), 'north': (0, -1), 'east': (1, 0), 'west': (-1, 0)}[facing]
    put(x + dx, 4, z + dz, f'stone_stairs[facing={OPP[facing]},half=bottom]')
    put(x + dx, 6, z + dz, f'stone_stairs[facing={OPP[facing]},half=top]')
    put(x - dx, 4, z - dz, 'stone_brick_slab[type=bottom]')

def flagpole(x, z, h=26):
    fill(x - 1, 1, z - 1, x + 1, 2, z + 1, 'stone_bricks')
    fill(x - 1, 3, z - 1, x + 1, 3, z + 1, 'stone_brick_slab[type=bottom]')
    fill(x, 3, z, x, h, z, 'spruce_fence')
    for y in (h * 2 // 3, h * 2 // 3 + 1):              # the square 斗
        for dx in (-1, 0, 1):
            for dz in (-1, 0, 1):
                if dx or dz:
                    put(x + dx, y, z + dz, 'dark_oak_slab[type=top]' if y > h * 2 // 3 else 'dark_oak_planks')
    put(x, h + 1, z, 'gold_block')

def paifang(cx, z, side=5, mid=11, h_mid=13, h_side=10):
    """戒石坊 / 辕门 style archway across the axis (openings along x)."""
    cols = [cx - mid // 2 - 1 - side - 1, cx - mid // 2 - 1, cx + mid // 2 + 1, cx + mid // 2 + 1 + side + 1]
    for i, x in enumerate(cols):
        top = h_mid if i in (1, 2) else h_side
        fill(x, 1, z, x, top, z, COLUMN)
        fill(x, 1, z - 1, x, 3, z - 1, 'smooth_stone')   # 夹杆石
        fill(x, 1, z + 1, x, 3, z + 1, 'smooth_stone')
        put(x, top + 1, z, 'gold_block')
    def bay(x1, x2, ybeam, roof_y):
        fill(x1, ybeam, z, x2, ybeam, z, BEAM_A)
        fill(x1, ybeam + 1, z, x2, ybeam + 1, z, BEAM_B)
        fill(x1, ybeam + 2, z, x2, ybeam + 2, z, 'spruce_stairs[facing=north,half=top]')
        fill(x1 - 1, roof_y, z - 1, x2 + 1, roof_y, z - 1, f'{TILE_ST}[facing=south,half=bottom]')
        fill(x1 - 1, roof_y, z + 1, x2 + 1, roof_y, z + 1, f'{TILE_ST}[facing=north,half=bottom]')
        fill(x1 - 1, roof_y, z, x2 + 1, roof_y, z, TILE)
        fill(x1 - 1, roof_y + 1, z, x2 + 1, roof_y + 1, z, RIDGE)
        for x in (x1 - 2, x2 + 2):
            put(x, roof_y + 1, z, RIDGE)
            put(x, roof_y + 2, z, RIDGE_ST + '[facing=north,half=bottom]')
        fill(x1, ybeam + 3, z, x2, roof_y - 1, z, BEAM_A)
    bay(cols[1] + 1, cols[2] - 1, h_mid - 3, h_mid + 2)
    bay(cols[0] + 1, cols[1] - 1, h_side - 3, h_side + 1)
    bay(cols[2] + 1, cols[3] - 1, h_side - 3, h_side + 1)
    # the plaque (公生明) facing south
    fill(cx - 2, h_mid - 3, z + 1, cx + 2, h_mid - 1, z + 1, 'blue_terracotta')
    for x in (cx - 1, cx, cx + 1):
        put(x, h_mid - 2, z + 1, 'gold_block')               # 公 生 明

def pavilion(cx, cz, r=4, h=6):
    """方亭 with a pyramidal (攒尖) roof and upturned corners."""
    fill(cx - r - 1, 0, cz - r - 1, cx + r + 1, 1, cz + r + 1, BASE)
    fill(cx - r - 1, 1, cz - r - 1, cx + r + 1, 1, cz + r + 1, PAVE)
    for dx in (-r, r):
        for dz in (-r, r):
            fill(cx + dx, 2, cz + dz, cx + dx, h + 1, cz + dz, COLUMN)
    for d in range(-r + 1, r):                         # benches and painted beams
        for (x, z) in ((cx + d, cz - r), (cx + d, cz + r), (cx - r, cz + d), (cx + r, cz + d)):
            put(x, h + 1, z, BEAM_A)
            put(x, h, z, 'spruce_trapdoor[facing=north,half=top]')
    for d in range(-r + 1, r):
        if abs(d) > 1:
            for (x, z) in ((cx + d, cz + r), (cx - r, cz + d), (cx + r, cz + d)):
                put(x, 2, z, 'spruce_slab[type=bottom]')
    y = h + 2
    k = 0
    while r + 1 - k >= 0:
        s = r + 1 - k
        for d in range(-s, s + 1):
            put(cx + d, y, cz - s, f'{TILE_ST}[facing=south,half=bottom]')
            put(cx + d, y, cz + s, f'{TILE_ST}[facing=north,half=bottom]')
            put(cx - s, y, cz + d, f'{TILE_ST}[facing=east,half=bottom]')
            put(cx + s, y, cz + d, f'{TILE_ST}[facing=west,half=bottom]')
        for dx in (-s, s):
            for dz in (-s, s):
                put(cx + dx, y, cz + dz, RIDGE)
        if k == 0:
            for dx in (-1, 1):
                for dz in (-1, 1):
                    put(cx + dx * (s + 1), y + 1, cz + dz * (s + 1), RIDGE_ST + '[facing=%s,half=bottom]' % ('south' if dz < 0 else 'north'))
        if s == 0:
            put(cx, y, cz, RIDGE)
        y += 1; k += 1
    put(cx, y, cz, 'gold_block'); put(cx, y + 1, cz, 'gold_block')

def pond(x1, z1, x2, z2):
    for x in range(x1, x2 + 1):
        for z in range(z1, z2 + 1):
            edge = x in (x1, x2) or z in (z1, z2)
            if edge:
                put(x, 0, z, 'stone_bricks'); put(x, 1, z, 'stone_brick_slab[type=bottom]')
            else:
                put(x, 0, z, 'water'); put(x, -1, z, 'water'); put(x, -2, z, 'dirt')
                if random.random() < 0.07:
                    put(x, 1, z, 'lily_pad')

def rockery(x, z, n=40):
    for _ in range(n):
        dx, dz = random.randint(-4, 4), random.randint(-3, 3)
        hgt = max(1, 6 - abs(dx) - abs(dz) // 2 + random.randint(-1, 2))
        fill(x + dx, 1, z + dz, x + dx, hgt, z + dz, random.choice(['tuff', 'andesite', 'stone', 'mossy_cobblestone', 'cobblestone']))

# ---------------------------------------------------------------------------
# the plan
# ---------------------------------------------------------------------------
AX = 150                                   # the central axis (x)
OUT_W, OUT_E, OUT_N, OUT_S = 34, 266, 12, 368

# ground: brick paving inside the walls (a grid of joints), a stone street outside
fill(OUT_W, 0, OUT_N, OUT_E, 0, OUT_S, PAVE)
for x in range(OUT_W, OUT_E + 1):
    for z in range(OUT_N, OUT_S + 1):
        if x % 6 == 0 or z % 6 == 0:
            put(x, 0, z, 'stone_bricks')
        elif random.random() < 0.12:
            put(x, 0, z, 'andesite')
fill(10, 0, 372, 290, 0, 394, 'stone_bricks')
fill(10, 0, 380, 290, 0, 386, 'smooth_stone')
for x in range(10, 291, 4):
    put(x, 0, 383, 'polished_andesite')
# grand axis path
for z in range(20, 400):
    for x in range(AX - 4, AX + 5):
        if (x, 0, z) in B:
            put(x, 0, z, 'smooth_stone' if abs(x - AX) < 4 else 'stone_bricks')

# outer walls (8 high), with the route walls and the lanes (更道)
wall(OUT_W, OUT_N, OUT_E, OUT_N, 8)
wall(OUT_W, OUT_N, OUT_W, OUT_S, 8)
wall(OUT_E, OUT_N, OUT_E, OUT_S, 8)
wall(OUT_W, OUT_S, OUT_E, OUT_S, 8, gaps=[(AX - 13, AX + 13)])
for x in (102, 198):                                     # central route walls
    wall(x, OUT_N + 2, x, OUT_S - 2, 7, gaps=[(330, 336), (200, 206), (120, 126)])
for x in (96, 204):                                      # outer sides of the lanes
    wall(x, OUT_N + 2, x, OUT_S - 2, 7, gaps=[(340, 346), (260, 266), (170, 176), (90, 96)])
for x in (97, 98, 99, 100, 101, 199, 200, 201, 202, 203):
    for z in range(OUT_N + 1, OUT_S):
        put(x, 0, z, 'stone_bricks' if (x + z) % 3 else 'smooth_stone')

# ---- the street front: screen wall, 辕门, flagpoles, lions ----
# 照壁 across the street
fill(AX - 28, 0, 397, AX + 28, 1, 400, BASE)
fill(AX - 26, 2, 398, AX + 26, 10, 399, BRICK)
fill(AX - 10, 3, 397, AX + 10, 9, 397, 'smooth_stone')
fill(AX - 8, 4, 397, AX + 8, 8, 397, 'chiseled_stone_bricks')
fill(AX - 2, 5, 396, AX + 2, 7, 396, 'cyan_terracotta')      # the painted centre medallion
put(AX, 6, 395, 'gold_block')
fill(AX - 27, 11, 397, AX + 27, 11, 397, f'{TILE_ST}[facing=north,half=bottom]')
fill(AX - 27, 11, 400, AX + 27, 11, 400, f'{TILE_ST}[facing=south,half=bottom]')
fill(AX - 27, 11, 398, AX + 27, 11, 399, TILE)
fill(AX - 27, 12, 398, AX + 27, 12, 399, RIDGE)
for x in (AX - 27, AX + 27):
    fill(x, 13, 398, x, 14, 399, RIDGE)
# east and west 辕门 across the street
for gx in (AX - 52, AX + 52):
    for z in (373, 393):
        fill(gx, 1, z, gx, 11, z, COLUMN)
        fill(gx - 1, 1, z, gx + 1, 2, z, 'smooth_stone')
    fill(gx, 9, 373, gx, 11, 393, BEAM_A)
    fill(gx, 10, 374, gx, 10, 392, BEAM_B)
    fill(gx, 12, 372, gx, 12, 394, 'spruce_stairs[facing=west,half=top]')
    fill(gx - 1, 13, 371, gx - 1, 13, 395, f'{TILE_ST}[facing=east,half=bottom]')
    fill(gx + 1, 13, 371, gx + 1, 13, 395, f'{TILE_ST}[facing=west,half=bottom]')
    fill(gx, 13, 371, gx, 13, 395, TILE)
    fill(gx, 14, 371, gx, 14, 395, RIDGE)
    fill(gx, 15, 371, gx, 15, 371, RIDGE); fill(gx, 15, 395, gx, 15, 395, RIDGE)
    fill(gx, 6, 381, gx, 8, 385, 'gold_block')
    fill(gx, 7, 382, gx, 7, 384, 'black_concrete')
# flagpoles, lions, lamp posts
flagpole(AX - 20, 376); flagpole(AX + 20, 376)
lion(AX - 10, 381, 'south'); lion(AX + 10, 381, 'south')
for x in range(30, 280, 14):
    if abs(x - AX) < 30: continue
    for z in (373, 393):
        fill(x, 1, z, x, 4, z, 'dark_oak_fence'); put(x, 5, z, 'red_wool'); put(x, 6, z, 'lantern[hanging=false]')

# ---- 1. 大门 (main gate): three bays, the plaque 直隶总督部院 ----
hall('south', AX, 375, [8, 11, 8], 13, 8, pb=2, porch=4, overhang=2, back_door=True)
fill(AX - 4, 3, 363, AX + 4, 7, 371, 'air')              # the passage through the gate
fill(AX - 5, 2, 371, AX + 5, 8, 371, 'red_concrete')     # the great red doors (open)
fill(AX - 4, 3, 371, AX + 4, 7, 371, 'air')
for x in (AX - 5, AX + 5):
    for y in (4, 6):
        put(x, y, 372, 'gold_block')                      # door studs
# 八字墙 splayed walls either side of the gate
for i in range(8):
    fill(AX - 14 - i, 1, 368 + i // 2, AX - 14 - i, 7, 368 + i // 2, BRICK)
    fill(AX + 14 + i, 1, 368 + i // 2, AX + 14 + i, 7, 368 + i // 2, BRICK)
    put(AX - 14 - i, 8, 368 + i // 2, TILE); put(AX + 14 + i, 8, 368 + i // 2, TILE)
    put(AX - 14 - i, 9, 368 + i // 2, RIDGE); put(AX + 14 + i, 9, 368 + i // 2, RIDGE)
# big red lanterns at the gate
for x in (AX - 9, AX + 9):
    put(x, 10, 374, 'chain'); fill(x, 8, 374, x, 9, 374, 'red_wool'); put(x, 7, 374, 'lantern[hanging=true]')
# drum stands (堂鼓) in front of the gate
for x in (AX - 18, AX + 18):
    fill(x, 1, 380, x, 2, 380, 'dark_oak_fence'); put(x, 3, 380, 'red_wool')

# ---- 2. 仪门 (ceremonial gate) with two side gates (角门) ----
hall('south', AX, 331, [8, 11, 8], 12, 8, pb=2, porch=3, back_door=True)
fill(AX - 4, 3, 320, AX + 4, 7, 328, 'air')
wall(103, 326, 136, 326, 7, gaps=[(118, 122)])
wall(164, 326, 197, 326, 7, gaps=[(178, 182)])
flower_gate('south', 120, 328, w=5, h=6); flower_gate('south', 180, 328, w=5, h=6)
for x in (AX - 22, AX + 22):
    tree(x, 345, 'locust'); tree(x, 358, 'locust')
for x in (112, 188):
    tree(x, 342, 'cypress'); tree(x, 356, 'cypress')

# ---- 3. 大堂院: 戒石坊 and the six boards (六科房) ----
paifang(AX, 302)
for front, line in (('east', 120), ('west', 180)):
    hall(front, 290, line, [6, 6, 6, 7, 6, 6, 6], 10, 6, pb=1, porch=2, overhang=2,
         curve=(1, 1, 2, 2, 2), plaque=False)
for z in (277, 307):
    tree(AX - 18, z, 'cypress', 17); tree(AX + 18, z, 'cypress', 17)
for x in (AX - 10, AX + 10):
    vat(x, 268); vat(x, 316)
for x in (AX - 16, AX - 13, AX + 13, AX + 16):              # stone lanterns
    if x in (AX - 13, AX + 13):
        fill(x, 1, 286, x, 2, 286, 'stone_brick_wall'); put(x, 3, 286, 'lantern[hanging=false]')

# ---- 4. 大堂 (the great hall): five bays on a high platform with a terrace ----
hall('south', AX, 258, [8, 8, 11, 8, 8], 20, 10, pb=3, porch=3, apron=6, overhang=3,
     curve=(1, 1, 1, 2, 1, 2, 2, 2, 2, 2, 3), throne=True, back_door=True)
wall(103, 248, 127, 248, 7); wall(173, 248, 197, 248, 7)
for x in (AX - 7, AX + 7):                                    # bronze tripods on the terrace
    put(x, 4, 262, 'polished_blackstone'); put(x, 5, 262, 'cauldron')

# ---- 5. 二堂院 and 二堂 (退思堂) ----
for front, line in (('east', 122), ('west', 178)):
    hall(front, 222, line, [6, 8, 6], 11, 7, pb=1, porch=2, curve=(1, 1, 2, 2, 2))
for x in (AX - 15, AX + 15):
    tree(x, 222, 'locust'); vat(x, 232)
hall('south', AX, 207, [7, 7, 10, 7, 7], 16, 9, pb=2, porch=3, apron=3, overhang=2,
     curve=(1, 1, 2, 1, 2, 2, 2, 2, 3), throne=True, back_door=True)
wall(103, 199, 131, 199, 7); wall(169, 199, 197, 199, 7)

# ---- 6. 内宅门: the wall between office and residence, with a 垂花门 ----
wall(103, 186, 197, 186, 8, gaps=[(AX - 5, AX + 5)])
flower_gate('south', AX, 188, w=9, h=8)

# ---- 7. 官邸 (third hall) and 8. 上房 (residence), each with side houses ----
for front, line in (('east', 120), ('west', 180)):
    hall(front, 168, line, [5, 7, 5], 10, 6, pb=1, porch=2, curve=(1, 1, 2, 2), plaque=False)
    hall(front, 116, line, [5, 7, 5], 10, 6, pb=1, porch=2, curve=(1, 1, 2, 2), plaque=False)
hall('south', AX, 154, [6, 6, 9, 6, 6], 14, 8, pb=2, porch=3, apron=2, back_door=True)
wall(103, 144, 133, 144, 7); wall(167, 144, 197, 144, 7)
hall('south', AX, 102, [6, 6, 9, 6, 6], 14, 8, pb=2, porch=3, apron=2, back_door=True,
     windows='glass')
wall(103, 92, 133, 92, 7); wall(167, 92, 197, 92, 7)
for x in (AX - 14, AX + 14):
    tree(x, 172, 'locust'); tree(x, 122, 'locust')
for (x, z) in ((AX - 8, 112), (AX + 8, 112), (AX - 8, 164), (AX + 8, 164)):
    fill(x, 0, z, x, 0, z, 'grass_block'); put(x, 1, z, 'flower_pot')

# ---- 9. the rear garden: pond, bridge, rockery, pavilion, trees ----
fill(103, 0, 14, 197, 0, 88, 'grass_block')
for z in range(14, 89):
    for x in range(AX - 2, AX + 3):
        put(x, 0, z, 'stone_bricks' if x in (AX - 2, AX + 2) else 'smooth_stone')
pond(112, 30, 140, 56)
pond(160, 24, 188, 46)
# a zigzag bridge (曲桥) across the west pond
legs = [((113, 43), (120, 43)), ((120, 43), (120, 36)), ((120, 36), (128, 36)), ((128, 36), (128, 48)), ((128, 48), (139, 48))]
for (ax, az), (bx, bz) in legs:
    for x in range(min(ax, bx), max(ax, bx) + 1):
        for z in range(min(az, bz), max(az, bz) + 1):
            fill(x - 1, 1, z - 1, x + 1, 1, z + 1, 'stone_brick_slab[type=top]')
for (ax, az), (bx, bz) in legs:
    for x in range(min(ax, bx), max(ax, bx) + 1):
        for z in range(min(az, bz), max(az, bz) + 1):
            for dx, dz in ((-2, 0), (2, 0), (0, -2), (0, 2)):
                q = (x + dx, 1, z + dz)
                if B.get(q, '').startswith('water') or q not in B or B[q] == 'lily_pad':
                    if B.get((x + dx, 0, z + dz)) == 'water':
                        put(x + dx, 2, z + dz, 'stone_brick_wall')
# a waterside pavilion hall (水榭) on the east bank, its porch over the water
hall('north', 126, 58, [5, 7, 5], 9, 6, pb=1, porch=2, curve=(1, 1, 2, 2), plaque=True, steps=False)
# winding pebble paths and flower beds
import math
for t in range(0, 400):
    a = t / 400.0
    x = int(round(106 + 40 * a + 4 * math.sin(a * 9)))
    z = int(round(86 - 14 * a + 3 * math.cos(a * 7)))
    for dx in (0, 1):
        if B.get((x + dx, 0, z)) == 'grass_block':
            put(x + dx, 0, z + 0, 'gravel' if (x + z) % 4 else 'smooth_stone')
for t in range(0, 400):
    a = t / 400.0
    x = int(round(154 + 40 * a + 4 * math.sin(a * 8)))
    z = int(round(84 - 30 * a + 3 * math.cos(a * 6)))
    for dx in (0, 1):
        if B.get((x + dx, 0, z)) == 'grass_block':
            put(x + dx, 0, z, 'gravel' if (x + z) % 4 else 'smooth_stone')
FLOWERS = ['poppy', 'red_tulip', 'pink_tulip', 'allium', 'oxeye_daisy', 'cornflower', 'azure_bluet', 'dandelion']
for (fx, fz) in ((112, 62), (140, 66), (160, 56), (188, 58), (172, 76), (118, 20), (184, 16)):
    for dx in range(-3, 4):
        for dz in range(-2, 3):
            if B.get((fx + dx, 0, fz + dz)) == 'grass_block' and (fx + dx, 1, fz + dz) not in B:
                put(fx + dx, 1, fz + dz, random.choice(FLOWERS))
for _ in range(500):
    x, z = random.randint(104, 196), random.randint(15, 87)
    if B.get((x, 0, z)) == 'grass_block' and (x, 1, z) not in B:
        put(x, 1, z, random.choice(['short_grass', 'short_grass', 'fern']))
pavilion(174, 62, r=4, h=6)
pavilion(AX, 70, r=5, h=7)
rockery(112, 76, 45); rockery(182, 30, 35)
for (x, z) in ((110, 20), (110, 66), (140, 80), (192, 70), (192, 20), (165, 80), (115, 84), (185, 84)):
    tree(x, z, random.choice(['locust', 'cypress']))
for z in range(16, 87):
    for x in (104, 196):
        put(x, 1, z, 'azalea_leaves'); put(x, 2, z, 'azalea_leaves')

# ---- east and west routes: courtyard houses (幕府院, 花厅, 六科办公) ----
def courtyard(x1, x2, z1, z2, garden=False):
    cx = (x1 + x2) // 2
    wall(x1, z2, x2, z2, 6, gaps=[(cx - 3, cx + 3)])
    flower_gate('south', cx, z2 + 1, w=5, h=6)
    if garden:
        fill(x1 + 1, 0, z1 + 1, x2 - 1, 0, z2 - 1, 'grass_block')
        pond(x1 + 5, z1 + 6, x2 - 16, z2 - 16)
        pavilion(x2 - 9, z2 - 10, r=3, h=5)
        rockery(x1 + 8, z2 - 7, 25)
        tree(x2 - 7, z1 + 6, 'locust')
        return
    hall('south', cx, z1 + 13, [6, 8, 6], 12, 7, pb=1, porch=2, curve=(1, 1, 2, 2, 2), plaque=(z1 % 2 == 0))
    hall('east', (z1 + z2) // 2 + 4, x1 + 10, [5, 6, 5], 9, 6, pb=1, porch=2, curve=(1, 1, 2, 2), plaque=False)
    hall('west', (z1 + z2) // 2 + 4, x2 - 10, [5, 6, 5], 9, 6, pb=1, porch=2, curve=(1, 1, 2, 2), plaque=False)
    tree(cx - 9, z2 - 9, 'locust'); tree(cx + 9, z2 - 9, random.choice(['locust', 'cypress']))
    vat(cx - 4, z1 + 17); vat(cx + 4, z1 + 17)
    for (px, pz) in ((cx - 14, z2 - 4), (cx + 14, z2 - 4)):
        fill(px, 1, pz, px, 2, pz, 'stone_brick_wall'); put(px, 3, pz, 'lantern[hanging=false]')
    for z in range(z1 + 14, z2):
        put(cx, 0, z, 'smooth_stone')

for (x1, x2) in ((36, 94), (206, 264)):
    for i, (z1, z2) in enumerate(((16, 86), (98, 168), (178, 252), (262, 338))):
        courtyard(x1 + 1, x2 - 1, z1, z2, garden=(x1 < 100 and i == 1) or (x1 > 200 and i == 0))

# ---------------------------------------------------------------------------
def write_blocks(path):
    with open(path, 'w') as f:
        for (x, y, z), b in B.items():
            if 0 <= x < W and 0 <= z < H:
                f.write(f'{x} {y} {z} {b}\n')

def write_osm(path):
    with open(path, 'w', encoding='utf-8') as f:
        f.write('<?xml version="1.0" encoding="UTF-8"?>\n<osm version="0.6" generator="zhili-yamen build.py">\n')
        f.write(f'<bounds minlat="{MIN_LAT}" minlon="{MIN_LNG}" maxlat="{MAX_LAT}" maxlon="{MAX_LNG}"/>\n')
        f.write('</osm>\n')

def main():
    if sys.argv[1] == '--blocks':
        write_blocks(sys.argv[2]); print(len(B), 'blocks'); return
    arnis, out = sys.argv[1], os.path.abspath(sys.argv[2])
    work = os.path.join(out, 'work'); os.makedirs(work, exist_ok=True)
    osm, extra = os.path.join(work, 'yamen.osm'), os.path.join(work, 'extra.txt')
    write_osm(osm); write_blocks(extra)
    print(f'{len(B)} blocks')
    for edition in (['--bedrock'], []) if os.environ.get('ALSO_JAVA') else (['--bedrock'],):
        gen = os.path.join(work, 'gen' + ('-bedrock' if edition else '-java'))
        shutil.rmtree(gen, ignore_errors=True); os.makedirs(gen)
        slat, slng = ll(AX, 389)
        subprocess.run([arnis, '--file', osm, '--bbox', f'{MIN_LAT},{MIN_LNG},{MAX_LAT},{MAX_LNG}',
                        '--mode', 'geo-only', '--overture', 'false', '--christmas', 'off',
                        '--canopy-height', 'false', '--world-time', '6000',
                        '--spawn-lat', str(slat), '--spawn-lng', str(slng),
                        *edition, '--output-dir', gen],
                       check=True, env=dict(os.environ, ARNIS_EXTRA_BLOCKS=extra))
    gen = os.path.join(work, 'gen-bedrock')
    src = next(os.path.join(gen, n) for n in os.listdir(gen) if n.endswith('.mcworld'))
    dst = os.path.join(out, '直隶总督署 Zhili Yamen.mcworld')
    with zipfile.ZipFile(src) as zi, zipfile.ZipFile(dst, 'w', zipfile.ZIP_DEFLATED) as zo:
        for item in zi.infolist():
            data = zi.read(item.filename)
            if item.filename == 'levelname.txt':
                data = '直隶总督署 Zhili Governor-General\'s Office'.encode('utf-8')
            zo.writestr(item, data)
    print('wrote', dst, os.path.getsize(dst), 'bytes')

if __name__ == '__main__':
    main()
