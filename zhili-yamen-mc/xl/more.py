"""More parts: walls, gates, doors, archways, the screen wall, lions, flagpoles,
pavilions, ponds and rockeries, at the large scale."""
import math, random
from parts import *

def wall(x1, z1, x2, z2, h=16, gaps=(), red=False):
    """A courtyard wall, three blocks thick, with a tiled coping. Gaps are ranges along the wall."""
    horiz = z1 == z2
    a, b = (min(x1, x2), max(x1, x2)) if horiz else (min(z1, z2), max(z1, z2))
    for t in range(a, b + 1):
        if any(g0 <= t <= g1 for g0, g1 in gaps):
            continue
        for d in (-1, 0, 1):
            x, z = (t, z1 + d) if horiz else (x1 + d, t)
            fill(x, 1, z, x, h // 3, z, WALL_LOW)
            fill(x, h // 3 + 1, z, x, h, z, 'red_terracotta' if red else WALL_UP)
            put(x, h + 1, z, TILE)
        # coping: tiles out over both faces and a small ridge
        for d, face in ((-2, 'south' if horiz else 'east'), (2, 'north' if horiz else 'west')):
            x, z = (t, z1 + d) if horiz else (x1 + d, t)
            put(x, h + 1, z, f'{TILE_ST}[facing={face},half=bottom]')
            put(x, h, z, f'{TILE_SL}[type=top]')
        x, z = (t, z1) if horiz else (x1, t)
        for d in (-1, 1):
            xx, zz = (t, z1 + d) if horiz else (x1 + d, t)
            put(xx, h + 2, zz, f'{TUBE_SL}[type=bottom]' if t % 3 else TUBE)
        put(x, h + 2, z, RIDGE); put(x, h + 3, z, RIDGE_DARK if t % 12 else 'chiseled_polished_blackstone')

def red_doors(F, a, b, y1, ytop, v, studs=True):
    """实榻大门: two closed vermilion leaves with gold studs (门钉), knockers and 门簪 above."""
    mid = (a + b) / 2
    for u in range(a, b + 1):
        for y in range(y1, ytop + 1):
            F.put(u, y, v, RED)
    if studs:
        for u in range(a + 2, b - 1, 3):
            if abs(u - mid) < 1.5: continue
            for y in range(y1 + 2, ytop - 1, 3):
                F.put(u, y, v + 1, GOLD)
    F.fill(int(mid), y1, v, int(math.ceil(mid)), ytop, v, 'red_nether_bricks')   # the seam
    ym = y1 + (ytop - y1) // 2
    for uu in (int(mid) - 2, int(math.ceil(mid)) + 2):                  # 铺首 knockers
        F.put(uu, ym, v + 1, GOLD)
        F.put(uu, ym - 1, v + 1, 'chain')
    for k in range(4):                                                  # 门簪
        uu = int(a + (b - a) * (k + 1) / 5)
        F.put(uu, ytop + 2, v + 1, GOLD)
        F.put(uu, ytop + 2, v + 2, BLUE)

def drum_stones(F, u, v, y1):
    """抱鼓石 beside a door: a stone base and a round drum."""
    F.fill(u - 1, y1, v, u + 1, y1 + 2, v + 3, 'smooth_quartz')
    for dv in range(-3, 4):
        for dy in range(-3, 4):
            if dv * dv + dy * dy <= 10:
                for du in (-1, 0, 1):
                    F.put(u + du, y1 + 6 + dy, v + 2 + dv, 'smooth_quartz' if dv * dv + dy * dy > 4 else 'quartz_block')

def gate_hall(front, cx, line, bays, D, H, pb, text, px=14, side_open=True):
    """大门 / 仪门: a hall with the doors in the middle line, closed red doors in the centre."""
    F, R, top = hall(front, cx, line, bays, D, H, pb, porch=D // 2, eave=9, back='columns',
                     gate=True, plaque_text=text, plaque_px=px, lanterns=3, facade='windows')
    U = sum(bays); us = [0]
    for b in bays: us.append(us[-1] + b)
    mid = len(bays) // 2
    vf = D - D // 2
    y1, yc = pb + 1, pb + H
    a, b = us[mid] + 2, us[mid + 1] - 2
    red_doors(F, a, b, y1, yc - 8, vf)
    F.fill(a, yc - 7, vf, b, yc - 7, vf, FRAME)
    drum_stones(F, a + 2, vf, y1); drum_stones(F, b - 2, vf, y1)
    if side_open:                                           # the side bays are the way in
        for i in (mid - 1, mid + 1):
            aa, bb = us[i] + 2, us[i + 1] - 2
            if i == 0: aa = 2
            if i == len(bays) - 1: bb = U - 2
            F.fill(aa + 3, y1, vf, bb - 3, y1 + int(H * 0.55), vf, 'air')
            F.fill(aa + 2, y1 + int(H * 0.55) + 1, vf, bb - 2, y1 + int(H * 0.55) + 1, vf, FRAME)
    return F, R, top

def flower_gate(front, cx, line, w=20, H=16, pb=2):
    """垂花门: a gate whose front beam carries two hanging lotus posts."""
    F, R, top = hall(front, cx, line, [w], 12, H, pb, porch=6, eave=6, back='columns', gate=True,
                     facade='windows', lanterns=0, skirt=3)
    yc = pb + H
    for u in (4, w - 4):                                    # 垂莲柱
        F.fill(u, yc - 6, 13, u, yc + 2, 13, RED)
        F.put(u, yc - 7, 13, GOLD)
        F.put(u, yc - 8, 13, 'red_wool')
    paint_beam(F, 4, w - 4, [yc - 3, yc - 4], 13, phase=0)
    F.fill(5, yc - 5, 13, w - 5, yc - 5, 13, 'red_terracotta')
    lantern(F, w // 2, yc - 6, 9, big=False)
    return F

def archway(cx, z, mid=36, side=22, hm=36, hs=28, text='公生明', back_text=None, px=12):
    """戒石坊: a four-post, three-bay wooden archway with tiled roofs, brackets and plaques."""
    xs = [cx - mid // 2 - side, cx - mid // 2, cx + mid // 2, cx + mid // 2 + side]
    for i, x in enumerate(xs):
        top = hm if i in (1, 2) else hs
        for dx, dz in ((0, 0), (1, 0), (-1, 0), (0, 1), (0, -1)):
            fill(x + dx, 1, z + dz, x + dx, top, z + dz, RED)
        fill(x - 2, 1, z - 4, x + 2, 7, z - 2, 'smooth_stone')          # 夹杆石
        fill(x - 2, 1, z + 2, x + 2, 7, z + 4, 'smooth_stone')
        fill(x - 2, 8, z - 4, x + 2, 8, z - 2, 'smooth_stone_slab[type=bottom]')
        fill(x - 2, 8, z + 2, x + 2, 8, z + 4, 'smooth_stone_slab[type=bottom]')
        put(x, top + 1, z, GOLD)
    Fz = Frame('south', 0, 0)
    def bay(x1, x2, yb, yr):
        # beams: 大额枋, 垫板, 小额枋, painted
        paint_beam(Frame('south', 0, z), x1, x2, [yb + 2, yb + 1], 0, phase=0)
        fill(x1, yb + 3, z, x2, yb + 3, z, RED)
        paint_beam(Frame('south', 0, z), x1, x2, [yb + 5, yb + 4], 0, phase=1)
        # 斗拱 under the roof
        for x in range(x1, x2 + 1):
            for dz, face in ((-1, 'north'), (1, 'south')):
                put(x, yb + 6, z + dz, f'spruce_stairs[facing={OPP[face]},half=top]' if x % 3 else GREEN)
                put(x, yb + 7, z + dz * 2, f'spruce_stairs[facing={OPP[face]},half=top]' if x % 3 else BLUE)
            put(x, yb + 6, z, BLUE if x % 3 else GOLD)
            put(x, yb + 7, z, GREEN)
        # a small hip-less roof (悬山 style) over the bay
        for x in range(x1 - 4, x2 + 5):
            for dz in range(-5, 6):
                y = yr - abs(dz) // 2 + (1 if abs(dz) == 5 else 0)
                tube = x % 3 == 1
                blk = (TUBE if tube else TILE)
                if abs(dz) % 2:
                    put(x, y, z + dz, f'{TUBE_SL if tube else TILE_SL}[type=bottom]')
                else:
                    put(x, y, z + dz, f'{TUBE_ST if tube else TILE_ST}[facing={"south" if dz < 0 else "north"},half=bottom]' if dz else blk)
                if abs(dz) <= 4:
                    fill(x, yb + 8, z + dz, x, y - 1, z + dz, 'spruce_planks')
            fill(x, yr + 1, z - 1, x, yr + 2, z + 1, RIDGE)
        for x, s in ((x1 - 4, 1), (x2 + 4, -1)):
            fill(x, yr + 1, z - 1, x, yr + 5, z + 1, RIDGE)
            put(x + s, yr + 5, z, RIDGE_ST + f'[facing={"west" if s > 0 else "east"},half=bottom]')
            put(x - s, yr + 6, z, RIDGE)
    bay(xs[1] + 2, xs[2] - 2, hm - 8, hm + 6)
    bay(xs[0] + 2, xs[1] - 2, hs - 8, hs + 6)
    bay(xs[2] + 2, xs[3] - 2, hs - 8, hs + 6)
    # 雀替
    for x, s in ((xs[1], 1), (xs[2], -1), (xs[0], 1), (xs[3], -1), (xs[1], -1), (xs[2], 1)):
        top = hm if x in (xs[1], xs[2]) else hs
        if (x == xs[1] and s < 0) or (x == xs[2] and s > 0): top = hs
        for k, ln in enumerate((6, 4, 2)):
            for t in range(ln):
                put(x + s * (2 + t), top - 9 - k, z, RED if t < ln - 1 else GOLD)
    # plaques, both sides
    plaque(Frame('south', 0, 0), cx, hm - 9, z + 1, text, px=px, field='blue_concrete')
    if back_text:
        plaque(Frame('north', 0, 0), -cx, hm - 9, -(z - 1), back_text, px=px, field='blue_concrete')

def screen_wall(cx, z, w=140, h=30, t=6):
    """照壁 facing north (towards the gate): a 须弥座 base, a framed panel and a tiled top."""
    x1, x2 = cx - w // 2, cx + w // 2
    fill(x1 - 2, 1, z - 2, x2 + 2, 2, z + t + 1, 'smooth_stone')
    fill(x1 - 1, 3, z - 1, x2 + 1, 3, z + t, 'stone_brick_slab[type=bottom]')
    fill(x1 - 1, 4, z - 1, x2 + 1, 6, z + t, 'polished_andesite')
    for x in range(x1 - 1, x2 + 2, 3):
        put(x, 5, z - 1, 'chiseled_stone_bricks')
    fill(x1, 7, z, x2, h, z + t - 1, WALL_UP)
    # the panel: a border, a diagonal lattice of square bricks and a carved centre
    for x in range(x1 + 6, x2 - 5):
        for y in range(10, h - 3):
            border = x in (x1 + 6, x2 - 6) or y in (10, h - 4)
            if border: blk = 'polished_andesite'
            elif ((x - y) % 6 == 0) or ((x + y) % 6 == 0): blk = 'stone_bricks'
            else: blk = 'smooth_stone'
            put(x, y, z - 1, blk)
    cy = (10 + h - 4) // 2
    for dx in range(-12, 13):
        for dy in range(-8, 9):
            if abs(dx) / 12 + abs(dy) / 8 <= 1:
                put(cx + dx, cy + dy, z - 2, 'chiseled_stone_bricks' if (abs(dx) / 12 + abs(dy) / 8) > 0.75 else 'polished_andesite')
    for dx in range(-4, 5):
        for dy in range(-4, 5):
            if dx * dx + dy * dy <= 17:
                put(cx + dx, cy + dy, z - 3, RED if dx * dx + dy * dy <= 6 else 'polished_andesite')
    # 四岔 corner ornaments
    for sx in (-1, 1):
        for sy in (-1, 1):
            for k in range(6):
                put(cx + sx * (w // 2 - 8 - k), cy + sy * (h // 2 - 8) - sy * 0, z - 2, 'chiseled_stone_bricks')
                put(cx + sx * (w // 2 - 8), cy + sy * (h // 2 - 8 - k // 2), z - 2, 'chiseled_stone_bricks')
    # tiled top with a ridge
    for x in range(x1 - 3, x2 + 4):
        for dz in range(-3, t + 3):
            d = min(dz + 3, t + 2 - dz)
            y = h + 1 + d // 2
            if d % 2: put(x, y, z + dz, f'{TILE_SL}[type=bottom]')
            else: put(x, y, z + dz, f'{TILE_ST}[facing={"south" if dz < t / 2 else "north"},half=bottom]')
        fill(x, h + 1, z, x, h + 2, z + t - 1, TILE)
        fill(x, h + 1 + (t + 5) // 4 + 1, z + t // 2 - 1, x, h + 1 + (t + 5) // 4 + 2, z + t // 2, RIDGE)
    for x, s in ((x1 - 3, 1), (x2 + 3, -1)):
        fill(x, h + 6, z + t // 2 - 1, x, h + 11, z + t // 2, RIDGE)
        put(x + s, h + 11, z + t // 2, RIDGE_DARK)

def lion(x, z, facing='south', male=True):
    """石狮 on a 须弥座 pedestal; sculpted from ellipsoids."""
    fill(x - 6, 1, z - 8, x + 6, 3, z + 8, 'smooth_stone')
    fill(x - 5, 4, z - 7, x + 5, 4, z + 7, 'stone_brick_slab[type=bottom]')
    fill(x - 5, 5, z - 7, x + 5, 7, z + 7, 'polished_andesite')
    fill(x - 6, 8, z - 8, x + 6, 8, z + 8, 'smooth_stone')
    sgn = 1 if facing == 'south' else -1
    def ell(cx, cy, cz, rx, ry, rz, blk):
        for dx in range(-rx, rx + 1):
            for dy in range(-ry, ry + 1):
                for dz in range(-rz, rz + 1):
                    if (dx / rx) ** 2 + (dy / ry) ** 2 + (dz / rz) ** 2 <= 1:
                        put(cx + dx, cy + dy, cz + dz, blk)
    ell(x, 12, z - sgn * 2, 4, 4, 5, 'stone')                     # haunches, sitting
    ell(x, 15, z + sgn * 1, 4, 5, 3, 'stone')                     # chest
    for dx in (-2, 2):                                             # front legs
        fill(x + dx, 9, z + sgn * 4, x + dx, 14, z + sgn * 4, 'stone')
        put(x + dx, 9, z + sgn * 5, 'stone_stairs[facing=%s,half=bottom]' % ('north' if sgn > 0 else 'south'))
    ell(x, 21, z + sgn * 2, 5, 4, 4, 'cobblestone')               # mane, curly
    ell(x, 21, z + sgn * 4, 3, 3, 3, 'stone')                     # face
    put(x - 1, 22, z + sgn * 7, 'black_concrete'); put(x + 1, 22, z + sgn * 7, 'black_concrete')
    fill(x - 1, 19, z + sgn * 7, x + 1, 19, z + sgn * 7, 'red_terracotta')
    if male:                                                       # a ball under the paw
        ell(x + 4, 10, z + sgn * 5, 1, 1, 1, 'chiseled_stone_bricks')
    else:
        ell(x - 4, 10, z + sgn * 5, 1, 1, 1, 'stone')

def flagpole(x, z, h=72):
    fill(x - 4, 1, z - 4, x + 4, 5, z + 4, 'smooth_stone')
    fill(x - 3, 6, z - 3, x + 3, 9, z + 3, 'polished_andesite')
    for dx, dz in ((0, 0), (1, 0), (0, 1), (1, 1)):
        fill(x + dx, 6, z + dz, x + dx, h, z + dz, 'spruce_log')
    for yy in (int(h * 0.62), int(h * 0.8)):                       # the two 斗
        for dx in range(-3, 5):
            for dz in range(-3, 5):
                edge = dx in (-3, 4) or dz in (-3, 4)
                put(x + dx, yy, z + dz, WOOD)
                if edge: put(x + dx, yy + 1, z + dz, 'dark_oak_slab[type=bottom]')
    fill(x, h + 1, z, x + 1, h + 2, z + 1, GOLD)
    # a long red banner
    for y in range(h - 26, h - 2):
        for t in range(2, 12):
            put(x + 1 + t, y, z, 'red_wool' if (y + t) % 9 else 'yellow_wool')

def pavilion(cx, cz, r=8, H=14, pb=2, eight=False):
    """方亭: four (or eight) columns, painted beams, benches and a curved pyramid roof."""
    fill(cx - r - 4, 0, cz - r - 4, cx + r + 4, pb, cz + r + 4, 'polished_andesite')
    fill(cx - r - 4, pb, cz - r - 4, cx + r + 4, pb, cz + r + 4, 'smooth_stone')
    cols = [(cx + sx * r, cz + sz * r) for sx in (-1, 1) for sz in (-1, 1)]
    if eight:
        cols += [(cx, cz - r), (cx, cz + r), (cx - r, cz), (cx + r, cz)]
    for (x, z) in cols:
        for dx, dz in ((0, 0), (1, 0), (-1, 0), (0, 1), (0, -1)):
            fill(x + dx, pb + 1, z + dz, x + dx, pb + H, z + dz, RED)
    yc = pb + H
    for d in range(-r + 2, r - 1):
        for (x, z, f) in ((cx + d, cz - r, 'south'), (cx + d, cz + r, 'south'), (cx - r, cz + d, 'east'), (cx + r, cz + d, 'east')):
            put(x, yc, z, BLUE if (d // 2) % 2 else GREEN)
            put(x, yc - 1, z, GREEN if (d // 2) % 2 else BLUE)
            put(x, yc - 2, z, 'spruce_trapdoor[facing=%s,half=top]' % f)          # 倒挂楣子
            if abs(d) > 2:
                put(x, pb + 2, z, 'spruce_slab[type=top]')                         # 坐凳
    for (x, z) in cols:
        for (dx, dz) in ((2, 0), (-2, 0), (0, 2), (0, -2)):
            for k in range(3):
                put(x + dx * (1 + k) // 2, yc - 3 - k, z + dz * (1 + k) // 2, RED if k < 2 else GOLD)
    # roof: rings of tiles climbing to a gold finial, corners swept up
    y = yc + 1
    R0 = r + 6
    for k in range(R0 + 1):
        s = R0 - k
        rise = 0 if k < 3 else 1
        for d in range(-s, s + 1):
            for (x, z, f) in ((cx + d, cz - s, 'south'), (cx + d, cz + s, 'north'), (cx - s, cz + d, 'east'), (cx + s, cz + d, 'west')):
                put(x, y, z, f'{TILE_ST}[facing={f},half=bottom]')
        for sx in (-1, 1):
            for sz in (-1, 1):
                put(cx + sx * s, y, cz + sz * s, RIDGE)
                put(cx + sx * s, y + 1, cz + sz * s, RIDGE_DARK if k else RIDGE)
        if k < R0:
            for d in range(-s + 1, s):
                for (x, z) in ((cx + d, cz - s + 1), (cx + d, cz + s - 1), (cx - s + 1, cz + d), (cx + s - 1, cz + d)):
                    if y - 1 > yc: put(x, y - 1, z, 'spruce_planks')
        if k in (0,):                                       # upturned corners (翼角)
            for sx in (-1, 1):
                for sz in (-1, 1):
                    put(cx + sx * (s + 1), y + 1, cz + sz * (s + 1), RIDGE_DARK)
                    put(cx + sx * (s + 2), y + 2, cz + sz * (s + 2), RIDGE_ST + '[facing=%s,half=bottom]' % ('south' if sz < 0 else 'north'))
        y += 1 if k < 4 else (1 if k % 2 == 0 else 1) + (1 if k > R0 - 4 else 0)
    put(cx, y, cz, GOLD); put(cx, y + 1, cz, GOLD); put(cx, y + 2, cz, 'gold_block')
    fill(cx - r + 1, yc + 1, cz - r + 1, cx + r - 1, yc + 1, cz + r - 1, 'light_blue_terracotta')

def pond(x1, z1, x2, z2, rail=True, seed=0):
    rnd = random.Random(seed)
    for x in range(x1, x2 + 1):
        for z in range(z1, z2 + 1):
            edge = x in (x1, x2) or z in (z1, z2)
            if edge:
                put(x, 0, z, 'smooth_stone')
                if rail:
                    put(x, 1, z, 'smooth_quartz' if (x + z) % 5 == 0 else 'stone_brick_wall')
                    if (x + z) % 5 == 0: put(x, 2, z, 'quartz_pillar')
            else:
                for y in (-3, -2, -1, 0): put(x, y, z, 'water')
                put(x, -4, z, 'dirt')
                if rnd.random() < 0.05: put(x, 1, z, 'lily_pad')

def rockery(x, z, rx=10, rz=8, h=14, seed=0):
    """太湖石 rockery: lumpy stone with holes."""
    rnd = random.Random(seed)
    mats = ['tuff', 'andesite', 'stone', 'diorite', 'mossy_cobblestone', 'polished_andesite']
    for dx in range(-rx, rx + 1):
        for dz in range(-rz, rz + 1):
            r = (dx / rx) ** 2 + (dz / rz) ** 2
            if r > 1: continue
            top = int(h * (1 - r) ** 0.7 * (0.6 + 0.6 * rnd.random()))
            for y in range(1, top + 1):
                if rnd.random() < 0.12 and 2 < y < top - 1: continue      # holes
                put(x + dx, y, z + dz, rnd.choice(mats))
    for _ in range(12):
        put(x + rnd.randint(-rx, rx), 1, z + rnd.randint(-rz, rz), 'fern')

def bridge(points, y=1):
    """A zigzag stone bridge (曲桥) through the given corners."""
    for (ax, az), (bx, bz) in zip(points, points[1:]):
        for x in range(min(ax, bx), max(ax, bx) + 1):
            for z in range(min(az, bz), max(az, bz) + 1):
                fill(x - 1, y, z - 1, x + 1, y, z + 1, 'smooth_stone_slab[type=top]')
    for (ax, az), (bx, bz) in zip(points, points[1:]):
        for x in range(min(ax, bx), max(ax, bx) + 1):
            for z in range(min(az, bz), max(az, bz) + 1):
                for dx, dz in ((-2, 0), (2, 0), (0, -2), (0, 2)):
                    q = (x + dx, y, z + dz)
                    if get(*q) in (None, 'lily_pad') and get(x + dx, 0, z + dz) == 'water':
                        put(x + dx, y + 1, z + dz, 'stone_brick_wall' if (x + z) % 4 else 'quartz_pillar')
