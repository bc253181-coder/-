"""Building parts for the large, detailed 直隶总督署 (about 4 blocks per metre).

Everything writes into one block map B[(x, y, z)] = block, y being the height above
the ground (y = 0 is the ground block itself). Buildings are drawn in local
coordinates: u runs along the ridge, v from the back column line (0) to the front
column line (D), and `front` is the world direction the building faces.
"""
import math, random, sys
from PIL import Image, ImageDraw, ImageFont

B = {}
_intern = {}
def put(x, y, z, b):
    B[(x, y, z)] = _intern.setdefault(b, b)
def get(x, y, z):
    return B.get((x, y, z))
def fill(x1, y1, z1, x2, y2, z2, b):
    b = _intern.setdefault(b, b)
    for x in range(min(x1, x2), max(x1, x2) + 1):
        for y in range(min(y1, y2), max(y1, y2) + 1):
            for z in range(min(z1, z2), max(z1, z2) + 1):
                B[(x, y, z)] = b

OPP = {'north': 'south', 'south': 'north', 'east': 'west', 'west': 'east'}

# ---- palette ----
TILE, TILE_ST, TILE_SL = 'deepslate_tiles', 'deepslate_tile_stairs', 'deepslate_tile_slab'
TUBE, TUBE_ST, TUBE_SL = 'polished_deepslate', 'polished_deepslate_stairs', 'polished_deepslate_slab'
RIDGE, RIDGE_ST, RIDGE_DARK = 'polished_blackstone_bricks', 'polished_blackstone_brick_stairs', 'polished_blackstone'
WALL_LOW, WALL_UP, WALL_CAP = 'deepslate_bricks', 'stone_bricks', 'smooth_stone'
STONE, STONE_ST, STONE_SL = 'smooth_stone', 'stone_brick_stairs', 'smooth_stone_slab'
COLUMN, RED = 'red_concrete', 'red_concrete'
BLUE, GREEN, WHITE, GOLD = 'blue_concrete', 'cyan_concrete', 'white_concrete', 'gold_block'
FRAME, PAPER = 'crimson_planks', 'white_stained_glass'   # paper lets lamplight through
WOOD = 'dark_oak_planks'

# ---------------------------------------------------------------------------
class Frame:
    """Local (u, v) -> world (x, z). u0/v0 are added so negative local values work."""
    def __init__(self, front, ox, oz):
        self.f, self.ox, self.oz = front, ox, oz
    def xz(self, u, v):
        f = self.f
        if f == 'south': return self.ox + u, self.oz + v
        if f == 'north': return self.ox - u, self.oz - v
        if f == 'east':  return self.ox + v, self.oz - u
        return self.ox - v, self.oz + u                      # west
    def d(self, tok):
        """World direction of a local direction: 'v+' (front), 'v-', 'u+', 'u-'."""
        f = self.f
        vplus = f
        uplus = {'south': 'east', 'north': 'west', 'east': 'north', 'west': 'south'}[f]
        return {'v+': vplus, 'v-': OPP[vplus], 'u+': uplus, 'u-': OPP[uplus]}[tok]
    def put(self, u, y, v, b):
        x, z = self.xz(u, v); put(x, y, z, b)
    def get(self, u, y, v):
        x, z = self.xz(u, v); return get(x, y, z)
    def fill(self, u1, y1, v1, u2, y2, v2, b):
        b = _intern.setdefault(b, b)
        for u in range(min(u1, u2), max(u1, u2) + 1):
            for v in range(min(v1, v2), max(v1, v2) + 1):
                x, z = self.xz(u, v)
                for y in range(min(y1, y2), max(y1, y2) + 1):
                    B[(x, y, z)] = b
    def stair(self, u, y, v, mat, tok, top=False):
        self.put(u, y, v, f'{mat}[facing={self.d(tok)},half={"top" if top else "bottom"}]')

def frame_at(front, cx, line):
    """A frame whose u=0 sits so the building of span U is centred on cx (caller offsets by -U/2),
    and whose v=0 is `line` (z for south/north, x for east/west buildings)."""
    if front == 'south': return Frame(front, cx, line)
    if front == 'north': return Frame(front, cx, line)
    if front == 'east':  return Frame(front, line, cx)
    return Frame(front, line, cx)

# ---------------------------------------------------------------------------
# text for plaques: glyphs from WenQuanYi Zen Hei
FONT = '/usr/share/fonts/truetype/wqy/wqy-zenhei.ttc'
def glyphs(text, px):
    """Bitmaps (list of rows of bools) for each character, px tall."""
    out = []
    for ch in text:
        best = None
        for idx in (1, 0):                                  # the 'Sharp' face has hand-hinted bitmaps
            try:
                f = ImageFont.truetype(FONT, px, index=idx)
            except Exception:
                continue
            im = Image.new('L', (px * 2, px * 2), 0)
            ImageDraw.Draw(im).text((px // 2, px // 2), ch, font=f, fill=255)
            bb = im.getbbox()
            if not bb: continue
            best = im.crop(bb); break
        w, h = best.size
        canvas = Image.new('L', (px, px), 0)
        canvas.paste(best, ((px - w) // 2, (px - h) // 2))
        out.append([[canvas.getpixel((x, y)) > 110 for x in range(px)] for y in range(px)])
    return out

def plaque(F, uc, ytop, v, text, px=11, field='black_concrete', ink=GOLD, frame=GOLD, outer=RED,
           vertical=False, gap=1):
    """A plaque centred at u=uc whose top row is ytop, facing local +v, one block thick at v."""
    gs = glyphs(text, px)
    n = len(gs)
    if vertical:
        w, h = px, n * px + (n - 1) * gap
    else:
        w, h = n * px + (n - 1) * gap, px
    W, H = w + 6, h + 6
    u0 = uc - W // 2
    for i in range(W):
        for j in range(H):
            edge = min(i, j, W - 1 - i, H - 1 - j)
            blk = outer if edge == 0 else frame if edge == 1 else field
            F.put(u0 + i, ytop - j, v, blk)
            F.put(u0 + i, ytop - j, v - 1, WOOD)
    for k, g in enumerate(gs):
        ox = 3 + (0 if vertical else k * (px + gap))
        oy = 3 + (k * (px + gap) if vertical else 0)
        for yy in range(px):
            for xx in range(px):
                if g[yy][xx]:
                    F.put(u0 + ox + xx, ytop - (oy + yy), v, ink)
    return W, H

# ---------------------------------------------------------------------------
# painted beams (旋子彩画): 箍头 at the ends, 找头 rosettes, a long 枋心 in the middle
def paint_beam(F, ua, ub, ys, v, phase=0):
    """Paint the beam running u=ua..ub over rows ys (top first) at depth v."""
    L = ub - ua + 1
    if L <= 0: return
    c1, c2 = (BLUE, GREEN) if phase % 2 == 0 else (GREEN, BLUE)
    n = len(ys)
    for k in range(L):
        u = ua + k
        d = min(k, L - 1 - k)                               # distance from the nearer end
        for r, y in enumerate(ys):
            if d < 2:                                       # 箍头
                blk = c2 if d == 0 else c1
            elif d < 2 + max(3, L // 4):                    # 找头: rosettes
                t = d - 2
                if n >= 2:
                    blk = WHITE if (t % 4 in (0, 3)) == (r % 2 == 0) else c1
                else:
                    blk = WHITE if t % 3 == 0 else c1
            else:                                           # 枋心
                if r in (0, n - 1) and n > 2:
                    blk = c2
                else:
                    blk = c2 if d == 2 + max(3, L // 4) else c1
            F.put(u, y, v, blk)

# ---------------------------------------------------------------------------
def column(F, u, v, y1, y2, base=True):
    for du, dv in ((0, 0), (1, 0), (-1, 0), (0, 1), (0, -1)):
        F.fill(u + du, y1, v + dv, u + du, y2, v + dv, COLUMN)
    if base:                                                # 柱础 (古镜)
        for du in range(-2, 3):
            for dv in range(-2, 3):
                if abs(du) + abs(dv) <= 3:
                    F.put(u + du, y1, v + dv, 'polished_andesite')

def lattice(F, ua, ub, ya, yb, v, step=3, motif=True):
    """步步锦-like lattice: a grid of frame bars over white paper."""
    for u in range(ua, ub + 1):
        for y in range(ya, yb + 1):
            i, j = u - ua, yb - y
            bar = (i % step == 0) or (j % step == 0)
            if motif and step >= 3 and (i // step + j // step) % 2 == 0 and i % step == step // 2 + 0 and j % step == step // 2:
                bar = True
            F.put(u, y, v, FRAME if bar else PAPER)

def geshan(F, ua, ub, y1, y2, v, door=False, open_mid=False):
    """A run of 隔扇 (door panels) or 槛窗 (window panels) between two columns."""
    w = ub - ua + 1
    n = max(2, round(w / 5))
    if door and n % 2: n += 1
    bounds = [ua + round(i * (w - 1) / n) for i in range(n + 1)]
    F.fill(ua, y1, v, ub, y1, v, FRAME)                    # 下槛
    F.fill(ua, y2, v, ub, y2, v, FRAME)
    for i in range(n):
        a, b = bounds[i], bounds[i + 1]
        F.fill(a, y1, v, a, y2, v, FRAME)
        F.fill(b, y1, v, b, y2, v, FRAME)
        ia, ib = a + 1, b - 1
        if ia > ib: continue
        if door and open_mid and i in (n // 2 - 1, n // 2):
            F.fill(ia, y1 + 1, v, ib, y2 - 1, v, 'air')    # the two middle leaves stand open
            continue
        h = y2 - y1 - 1
        if door:
            q = max(2, round(h * 0.34))                    # 裙板, 绦环板, 格心
            F.fill(ia, y1 + 1, v, ib, y1 + q, v, FRAME)
            if ib - ia >= 2 and q >= 3:
                F.fill(ia + 1, y1 + 2, v, ib - 1, y1 + q - 1, v, 'red_terracotta')
            F.fill(ia, y1 + q + 1, v, ib, y1 + q + 1, v, FRAME)
            F.put((ia + ib) // 2, y1 + q + 1, v, GOLD)
            lattice(F, ia, ib, y1 + q + 2, y2 - 1, v)
        else:
            lattice(F, ia, ib, y1 + 1, y2 - 1, v)

def lantern(F, u, ytop, v, big=True):
    """宫灯: a red lantern with gold caps and a tassel, hanging from ytop."""
    F.put(u, ytop, v, 'chain')
    F.put(u, ytop - 1, v, 'chain')
    y = ytop - 2
    r = 1 if big else 0
    F.fill(u - r, y, v - r, u + r, y, v + r, GOLD)
    F.fill(u - r, y - 1, v - r, u + r, y - 3, v + r, 'red_wool')
    if big:
        for du, dv in ((-1, -1), (1, -1), (-1, 1), (1, 1)):
            F.put(u + du, y - 1, v + dv, 'air'); F.put(u + du, y - 3, v + dv, 'air')
        F.fill(u - 1, y - 2, v - 1, u + 1, y - 2, v + 1, 'red_stained_glass')   # lit silk
        F.put(u, y - 2, v, 'shroomlight')
    else:
        F.put(u, y - 2, v, 'shroomlight')
    F.fill(u - r, y - 4, v - r, u + r, y - 4, v + r, GOLD)
    F.put(u, y - 5, v, 'red_wool')
    F.put(u, y - 6, v, 'chain')

# ---------------------------------------------------------------------------
class Roof:
    """A curved hard-gable roof over u0..u1 and v_lo..v_hi with the ridge at vc."""
    def __init__(self, F, u0, u1, v_lo, v_hi, vc, y_e, half, eave_f, eave_b):
        self.F, self.u0, self.u1, self.v_lo, self.v_hi, self.vc = F, u0, u1, v_lo, v_hi, vc
        self.y_e, self.half, self.ef, self.eb = y_e, half, eave_f, eave_b
    def h(self, v):
        x = abs(v - self.vc)                                 # horizontal distance from the ridge
        half = self.half
        if x <= half:
            t = (half - x) / half
            return self.y_e + 5 + half * (0.5 * t + 0.55 * t ** 2.6 / 2.6)
        o = x - half
        eave = self.ef if v > self.vc else self.eb
        lift = 0.45 * max(0.0, o - (eave - 3)) ** 1.25
        return self.y_e + 5 - 0.47 * o + lift
    def surf(self, u, v):
        tube = (u - self.u0) % 3 == 1 and self.u0 + 1 < u < self.u1 - 1
        return round(2 * (self.h(v) + (0.5 if tube else 0.0))), tube
    def top_y(self, u, v):
        S, _ = self.surf(u, v)
        return (S - 1) // 2 if S % 2 else S // 2 - 1
    def build(self, under='spruce_planks', rafters=True, wall_v=(None, None)):
        F = self.F
        for v in range(self.v_lo, self.v_hi + 1):
            toward = 'v-' if v > self.vc else 'v+'
            vn = v - 1 if v > self.vc else v + 1
            for u in range(self.u0, self.u1 + 1):
                S, tube = self.surf(u, v)
                Sn, _ = self.surf(u, vn)
                st, sl, full = (TUBE_ST, TUBE_SL, TUBE) if tube else (TILE_ST, TILE_SL, TILE)
                if S % 2:
                    y = (S - 1) // 2; F.put(u, y, v, f'{sl}[type=bottom]')
                elif Sn > S:
                    y = S // 2 - 1; F.stair(u, y, v, st, toward)
                else:
                    y = S // 2 - 1; F.put(u, y, v, full)
                F.fill(u, y - 2, v, u, y - 1, v, TILE)
                outside = (wall_v[0] is not None and (v < wall_v[0] or v > wall_v[1]))
                if outside:                                  # eave underside: boards and rafters
                    F.put(u, y - 3, v, under)
                    if rafters and (u - self.u0) % 2 == 0 and self.u0 + 1 < u < self.u1 - 1:
                        F.put(u, y - 4, v, WOOD)
            # painted rafter ends along the eave
        for v, tok in ((self.v_lo, 'v-'), (self.v_hi, 'v+')):
            for u in range(self.u0 + 2, self.u1 - 1):
                y = self.top_y(u, v)
                if (u - self.u0) % 2 == 0:
                    F.put(u, y - 3, v, BLUE)
                    F.put(u, y - 4, v, WHITE if (u - self.u0) % 4 == 0 else GREEN)
    def ridge(self, beasts=True, size=1.0):
        """正脊 with 吻 at both ends, 垂脊 down both gables with 垂兽 and small beasts."""
        F = self.F
        vc = int(round(self.vc))
        ytop = max(self.top_y(u, vv) for u in range(self.u0, self.u1 + 1) for vv in (vc - 1, vc, vc + 1))
        yb = ytop + 1
        hR = max(3, int(round(4 * size)))
        for u in range(self.u0 + 1, self.u1):
            for vv in range(vc - 2, vc + 3):                # 当沟 down to the tiles
                y0 = self.top_y(u, vv)
                F.fill(u, y0 + 1, vv, u, yb, vv, TILE if abs(vv - vc) == 2 else RIDGE_DARK)
            for vv in range(vc - 1, vc + 2):
                F.fill(u, yb + 1, vv, u, yb + hR - 1, vv, RIDGE)
            F.put(u, yb + 1, vc - 1, RIDGE_DARK); F.put(u, yb + 1, vc + 1, RIDGE_DARK)   # 群色条
            F.stair(u, yb + hR, vc - 1, RIDGE_ST, 'v+'); F.stair(u, yb + hR, vc + 1, RIDGE_ST, 'v-')
            F.put(u, yb + hR, vc, RIDGE)
            if (u - self.u0) % 10 == 5:
                F.put(u, yb + 2, vc - 2, 'chiseled_polished_blackstone')
                F.put(u, yb + 2, vc + 2, 'chiseled_polished_blackstone')
        top = yb + hR
        if beasts:
            for end, sgn in ((self.u0 + 1, +1), (self.u1 - 1, -1)):
                wen(F, end, top, vc, sgn, size)
        # 垂脊 along both gables
        for ug, sgn in ((self.u0 + 1, +1), (self.u1 - 1, -1)):
            for v in range(self.v_lo + 1, self.v_hi):
                if abs(v - vc) <= 2: continue
                y = max(self.top_y(ug, v), self.top_y(ug + sgn, v))
                F.fill(ug, y + 1, v, ug, y + 2, v, RIDGE)
                F.fill(ug + sgn, y + 1, v, ug + sgn, y + 1, v, RIDGE_DARK)
                F.stair(ug, y + 3, v, RIDGE_ST, 'v-' if v > vc else 'v+')
            for side in (+1, -1):
                vb = vc + side * int(self.half - 3)        # 垂兽 just inside the eave column line
                y = self.top_y(ug, vb) + 3
                F.fill(ug - 1, y, vb - 1, ug + 1, y + 2, vb + 1, RIDGE)
                F.stair(ug, y + 1, vb + 2 * side, RIDGE_ST, 'v-' if side > 0 else 'v+', top=True)
                F.put(ug, y + 3, vb, RIDGE_DARK)
                for k in (1, 2, 3):                         # 小兽 towards the eave
                    vk = vb + side * (2 + 2 * k)
                    if (side > 0 and vk >= self.v_hi) or (side < 0 and vk <= self.v_lo): break
                    yk = self.top_y(ug, vk) + 3
                    F.put(ug, yk, vk, RIDGE_DARK)
                    F.stair(ug, yk + 1, vk, RIDGE_ST, 'v-' if side > 0 else 'v+')
        return top

def wen(F, u, ybase, vc, sgn, size=1.0):
    """正吻: a big ridge-end ornament. sgn=+1 at the west end (mouth faces +u), -1 at the east."""
    s = max(0.7, size)
    H, W = int(round(10 * s)), int(round(6 * s))
    for j in range(H):
        for i in range(W):
            # body tapering towards the top, mouth notch at the bottom inside
            if j > H * 0.55 and i > W - 1 - int((H - j) * 0.6): continue
            if j < 3 and i >= W - 2 and j >= 1: continue
            for dv in (-1, 0, 1):
                F.put(u + sgn * i, ybase + 1 + j - 0, vc + dv, RIDGE)
    # the curled tail (卷尾) on the outside top
    R = max(2, int(round(3 * s)))
    cu, cy = u - sgn * 0, ybase + H + R - 1
    for a in range(0, 300, 6):
        t = math.radians(a + 200)
        uu = int(round(cu - sgn * R * math.cos(t)))
        yy = int(round(cy + R * math.sin(t)))
        for dv in (-1, 0, 1):
            F.put(uu, yy, vc + dv, RIDGE)
    # 剑把 (the sword handle) standing on the back and the eye
    F.fill(u + sgn * (W - 2), ybase + H, vc, u + sgn * (W - 2), ybase + H + 3, vc, RIDGE_DARK)
    F.put(u + sgn * (W - 3), ybase + H + 2, vc, RIDGE_DARK)
    F.put(u + sgn * (W - 1), ybase + H + 2, vc, RIDGE_DARK)
    for dv in (-2, 2):
        F.put(u + sgn * (W - 3), ybase + 4, vc + dv // 2, 'chiseled_polished_blackstone')

# ---------------------------------------------------------------------------
def platform(F, ua, ub, va, vb, h, mat_top=STONE):
    """台基: 土衬, 陡板 and 阶条石 around a paved top at height h."""
    F.fill(ua - 1, 0, va - 1, ub + 1, 0, vb + 1, 'polished_andesite')          # 土衬
    F.fill(ua, 1, va, ub, h - 1, vb, 'polished_andesite')                      # body
    for u in range(ua, ub + 1):                                               # 陡板 panels
        for v in (va, vb):
            if (u - ua) % 8 == 0:
                F.fill(u, 1, v, u, h - 1, v, 'stone_bricks')
    for v in range(va, vb + 1):
        for u in (ua, ub):
            if (v - va) % 8 == 0:
                F.fill(u, 1, v, u, h - 1, v, 'stone_bricks')
    F.fill(ua, h, va, ub, h, vb, 'polished_andesite')
    for u in range(ua, ub + 1):                                               # 阶条石 edge
        F.put(u, h, va, mat_top); F.put(u, h, vb, mat_top)
        F.put(u, h, va + 1, mat_top); F.put(u, h, vb - 1, mat_top)
    for v in range(va, vb + 1):
        F.put(ua, h, v, mat_top); F.put(ub, h, v, mat_top)
        F.put(ua + 1, h, v, mat_top); F.put(ub - 1, h, v, mat_top)

def steps(F, uc, w, v_edge, h, tok_out='v+'):
    """踏跺 with 垂带 down from a platform edge at v_edge (outwards = +v), centred at uc."""
    sgn = 1 if tok_out == 'v+' else -1
    up = 'v-' if tok_out == 'v+' else 'v+'
    for j in range(h):
        y = h - 1 - j                                       # the tread height of this step
        for k in (0, 1):
            v = v_edge + sgn * (1 + 2 * j + k)
            F.fill(uc - w, 0, v, uc + w, y, v, STONE)
            if k == 1:
                for u in range(uc - w, uc + w + 1):
                    F.stair(u, y, v, STONE_ST, up)
            for u in (uc - w - 2, uc - w - 1, uc + w + 1, uc + w + 2):   # 垂带: the sloping side slabs
                yy = h - j if k == 0 else h - j - 1
                F.fill(u, 0, v, u, max(0, yy - 1), v, 'polished_andesite')
                if yy >= 1:
                    if k == 0:
                        F.put(u, yy, v, f'{STONE_SL}[type=bottom]')
                    else:
                        F.stair(u, yy, v, 'polished_andesite_stairs', up)

def balustrade(F, ua, ub, va, vb, y, open_spans=()):
    """Stone balustrade (望柱 and 栏板) around a rectangle at height y (sits on top of y-1)."""
    pts = []
    for u in range(ua, ub + 1): pts += [(u, va), (u, vb)]
    for v in range(va + 1, vb): pts += [(ua, v), (ub, v)]
    for (u, v) in pts:
        if any(a <= u <= b for (a, b, side) in open_spans if (side == 'vb' and v == vb) or (side == 'va' and v == va)):
            continue
        post = ((u - ua) % 5 == 0) if v in (va, vb) else ((v - va) % 5 == 0)
        if u in (ua, ub) and v in (va, vb): post = True
        if post:
            F.fill(u, y, v, u, y + 2, v, 'smooth_quartz')
            F.put(u, y + 3, v, 'quartz_pillar')
        else:
            F.put(u, y, v, 'smooth_quartz')
            F.put(u, y + 1, v, 'stone_brick_wall')
            F.put(u, y + 2, v, 'smooth_quartz_slab[type=bottom]')

# ---------------------------------------------------------------------------
def hall(front, cx, line, bays, D, H, pb, porch, eave=9, back='wall', facade='doors',
         skirt=6, rise=1.0, plaque_text=None, plaque_px=11, lanterns=2, throne=False,
         back_door=False, gate=False, apron=0, rail=False, side_steps=False, mid_screen=False):
    """A detailed hard-gable hall. bays: column spacing (u); D: back-to-front column depth.
    H: column height; pb: platform height; porch: depth of the front porch.
    back: 'wall' (a back wall) or 'columns' (open, like a gate). Returns the Frame."""
    U = sum(bays)
    F = frame_at(front, 0, 0)
    # centre the span on cx and put v=0 at the back line, front line at `line`
    if front == 'south': F = Frame(front, cx - U // 2, line - D)
    elif front == 'north': F = Frame(front, cx + U // 2, line + D)
    elif front == 'east': F = Frame(front, line - D, cx + U // 2)
    else: F = Frame(front, line + D, cx - U // 2)
    us = [0]
    for b in bays: us.append(us[-1] + b)
    vf = D - porch                                          # the facade (金柱) line
    y1 = pb + 1                                             # first block above the floor
    yc = pb + H                                             # column top
    ye = yc + 2                                             # top of the purlin
    # --- platform
    va, vb = -skirt, D + skirt
    platform(F, -skirt, U + skirt, va, vb + apron, pb)
    # floor inside: square bricks
    for u in range(2, U - 1):
        for v in range(2, vf):
            F.put(u, pb, v, 'polished_deepslate' if ((u // 3) + (v // 3)) % 2 else 'deepslate_tiles')
    if rail and apron:
        half_open = bays[len(bays) // 2] // 2
        balustrade(F, -skirt, U + skirt, D + skirt + 1, D + skirt + apron, pb + 1,
                   open_spans=[(-skirt, U + skirt, 'va'), (U // 2 - half_open, U // 2 + half_open, 'vb')])
    # --- steps: the middle bay, and the side bays for the grandest halls
    mid = len(bays) // 2
    cmid = (us[mid] + us[mid + 1]) // 2
    steps(F, cmid, bays[mid] // 2 - 4, D + skirt + apron, pb)
    if side_steps:
        for i in (mid - 1, mid + 1):
            steps(F, (us[i] + us[i + 1]) // 2, bays[i] // 2 - 5, D + skirt + apron, pb)
    if back == 'columns' or back_door:
        steps(F, cmid, bays[mid] // 2 - 4, -skirt, pb, tok_out='v-')
    # --- gable walls (with 墀头) and the back wall
    def roof_bottom(u, v):
        return R.top_y(u, v) - 3
    R = Roof(F, -2, U + 2, -eave, D + eave, D / 2, ye, D / 2, eave, eave)
    for g in (0, U):
        for u in (g - 1, g, g + 1):
            for v in range(-1, D + 2):
                top = R.top_y(u, v) - 1
                F.fill(u, y1, v, u, min(top, y1 + H // 3), v, WALL_LOW)
                F.fill(u, y1 + H // 3 + 1, v, u, top, v, WALL_UP)
        # 博缝 along the gable top, just outside the wall
        bu = g - 2 if g == 0 else g + 2
        for v in range(-eave, D + eave + 1):
            t = R.top_y(bu, v)
            F.fill(bu, t - 2, v, bu, t - 1, v, 'polished_andesite')
        # 墀头 corbels at the front (and the back) ends
        for (vbase, sgn) in ((D + 1, 1), (-1, -1)):
            for k, ystart in ((1, yc - 5), (2, yc - 2), (3, yc)):
                vv = vbase + sgn * k
                for u in (g - 1, g, g + 1):
                    topy = R.top_y(u, vv) - 1
                    F.fill(u, ystart, vv, u, topy, vv, WALL_UP)
                    F.stair(u, ystart, vv, STONE_ST, 'v-' if sgn > 0 else 'v+', top=True)
                    F.put(u, ystart + 2, vv, 'chiseled_stone_bricks')
            for u in (g - 1, g, g + 1):                      # 戗檐 carved panel
                F.fill(u, yc - 9, vbase, u, yc - 6, vbase, 'chiseled_stone_bricks')
    if back == 'wall':
        for v in (-1, 0, 1):
            for u in range(-1, U + 2):
                F.fill(u, y1, v, u, y1 + H // 3, v, WALL_LOW)
                F.fill(u, y1 + H // 3 + 1, v, u, ye, v, WALL_UP)
        for i in range(len(bays)):                          # high back windows
            a, b = us[i] + 3, us[i + 1] - 3
            if i == mid and back_door: continue
            if b - a >= 4:
                lattice(F, a + 1, b - 1, yc - 8, yc - 4, 1, step=2, motif=False)
                F.fill(a + 1, yc - 8, -1, b - 1, yc - 4, 0, 'air')
                for vv in (-1, 0):
                    lattice(F, a + 1, b - 1, yc - 8, yc - 4, vv, step=2, motif=False)
        if back_door:
            a, b = us[mid] + 4, us[mid + 1] - 4
            F.fill(a, y1, -1, b, y1 + int(H * 0.62), 1, 'air')
            F.fill(a - 1, y1 + int(H * 0.62) + 1, -1, b + 1, y1 + int(H * 0.62) + 1, 1, FRAME)
    # --- columns: the front porch line, the facade line, and the back line when open
    lines = [D, vf] if porch else [D]
    if back == 'columns': lines.append(0)
    for v in lines:
        for u in us[1:-1]:
            column(F, u, v, y1, yc)
    # --- beams (檩, 垫板, 枋) on every column line, painted
    for v in lines + ([0] if back == 'wall' else []):
        for i in range(len(bays)):
            a, b = us[i] + 2, us[i + 1] - 2
            if i == 0: a = 2
            if i == len(bays) - 1: b = U - 2
            paint_beam(F, a, b, [yc - 1, yc - 2], v, phase=i + (1 if v == vf else 0))
            F.fill(a, yc, v, b, yc, v, RED)                   # 垫板
        paint_beam(F, 2, U - 2, [ye, ye - 1], v, phase=1)    # 檩 runs over the column tops
        for u in us[1:-1]:
            F.fill(u, ye - 1, v, u, ye, v, GOLD if v == D else GREEN)
    # 雀替 under the porch beams
    for u in us[1:-1]:
        for sgn in (1, -1):
            for k, (ln, blk) in enumerate(((7, BLUE), (5, RED), (3, RED), (1, GOLD))):
                for t in range(ln):
                    F.put(u + sgn * (2 + t), yc - 3 - k, D, blk if t < ln - 1 else GOLD)
    for v in (D,):                                          # 雀替 against the gables
        for g, sgn in ((0, 1), (U, -1)):
            for k, ln in enumerate((5, 3, 1)):
                for t in range(ln):
                    F.put(g + sgn * (2 + t), yc - 3 - k, v, RED if t < ln - 1 else GOLD)
    # --- facade: doors in the middle bay(s), windows elsewhere; frames up to the beams
    for i in range(len(bays)):
        a, b = us[i] + 2, us[i + 1] - 2
        if i == 0: a = 2
        if i == len(bays) - 1: b = U - 2
        top = yc - 3
        F.fill(a, top, vf, b, top, vf, FRAME)                 # 上槛
        lattice(F, a, b, top - 3, top - 1, vf, step=2, motif=False)   # 横披
        F.fill(a, top - 4, vf, b, top - 4, vf, FRAME)        # 中槛
        if gate and i == mid:
            continue
        if facade == 'doors' and (i == mid or (len(bays) >= 5 and abs(i - mid) == 1 and facade == 'doors' and H >= 26)):
            geshan(F, a, b, y1, top - 5, vf, door=True, open_mid=(i == mid))
        else:
            sill = y1 + max(3, (top - 5 - y1) // 3)
            F.fill(a, y1, vf, b, sill - 1, vf, WALL_LOW)      # 槛墙
            F.fill(a, sill - 1, vf, b, sill - 1, vf, STONE)
            geshan(F, a, b, sill, top - 5, vf, door=False)
    # gable ends of the facade line are brick
    # --- ceilings: painted coffers (天花) inside and in the porch
    yceil = ye + 1
    for u in range(2, U - 1):
        for v in range(2, D - 1):
            if back == 'columns' and v < 2: continue
            g = (u % 6 == 0) or (v % 6 == 0)
            F.put(u, yceil, v, 'green_terracotta' if g else ('light_blue_terracotta' if (u % 6, v % 6) != (3, 3) else GOLD))
    # --- roof
    R.build(wall_v=(-1, D + 1))
    rtop = R.ridge(beasts=True, size=max(0.8, D / 40))
    # --- plaque over the middle bay, in the porch
    if plaque_text:                                         # hung under the eave, in front of the beams
        plaque(F, cmid, ye + 1, D + 2, plaque_text, px=plaque_px)
    # --- lanterns
    if lanterns:
        for i in range(len(bays)):
            if abs(i - mid) == 1 or (lanterns > 2 and abs(i - mid) == 2):
                uu = (us[i] + us[i + 1]) // 2
                lantern(F, uu, yc - 3, D - max(1, porch // 2) if porch else D + 2)
    # 宫灯 inside, down the middle of the hall
    vin = (D - porch) // 2 + 6 if porch else D // 2
    for i in range(len(bays)):
        if i == mid and throne: continue
        lantern(F, (us[i] + us[i + 1]) // 2, yceil - 1, vin)
    if throne:
        throne_set(F, cmid, y1, 3, bays[mid] + 8, H)
    if mid_screen:
        pass
    return F, R, rtop

def throne_set(F, uc, y1, vback, w, H):
    """暖阁 in a hall: a dais, the 海水朝日 screen, the 公案 desk, a chair and plaque."""
    F.fill(uc - w // 2 - 2, y1 - 1, vback, uc + w // 2 + 2, y1, vback + 10, WOOD)        # dais
    F.fill(uc - w // 2 - 2, y1, vback, uc + w // 2 + 2, y1, vback + 10, 'red_carpet')
    # the screen: waves, rocks and a red sun, in a gold frame
    sh = min(H - 6, 16)
    for i in range(-w // 2, w // 2 + 1):
        for j in range(sh):
            edge = abs(i) == w // 2 or j in (0, sh - 1)
            if edge: blk = GOLD
            else:
                yy = j
                wave = yy < sh * 0.4 and ((i + yy) % 4 in (0, 1))
                if yy < sh * 0.4: blk = WHITE if wave else BLUE
                elif (i * i) + (yy - sh * 0.62) ** 2 * 2.2 < (w / 8) ** 2: blk = RED
                else: blk = 'light_blue_terracotta'
            F.put(uc + i, y1 + 1 + j, vback, blk)
    F.fill(uc - w // 2, y1 + 1 + sh, vback, uc + w // 2, y1 + 1 + sh, vback, GOLD)
    # desk with a red cloth and the official's things
    F.fill(uc - 5, y1 + 1, vback + 7, uc + 5, y1 + 2, vback + 7, 'red_wool')
    F.fill(uc - 5, y1 + 3, vback + 7, uc + 5, y1 + 3, vback + 7, WOOD)
    F.put(uc - 3, y1 + 4, vback + 7, 'lantern[hanging=false]')
    F.put(uc + 3, y1 + 4, vback + 7, 'flower_pot')
    F.put(uc, y1 + 4, vback + 7, 'black_concrete')
    F.stair(uc, y1 + 1, vback + 4, 'dark_oak_stairs', 'v-')
    F.fill(uc - 1, y1 + 2, vback + 3, uc + 1, y1 + 3, vback + 3, WOOD)

# ---------------------------------------------------------------------------
def tree(x, z, kind='locust', h=None, seed=None):
    rnd = random.Random(seed if seed is not None else x * 7919 + z)
    if kind == 'cypress':                                   # 古柏
        h = h or rnd.randint(26, 34)
        for y in range(1, h):
            lean = int(1.5 * math.sin(y / 6.0))
            put(x + lean, y, z, 'spruce_log')
            if y < h * 0.35: put(x + lean + 1, y, z, 'spruce_log'); put(x + lean, y, z + 1, 'spruce_log')
        for y in range(int(h * 0.3), h + 3):
            t = (h + 3 - y) / (h * 0.75)
            r = max(1.0, min(6.0, 6 * t)) * (0.8 + 0.4 * rnd.random())
            lean = int(1.5 * math.sin(y / 6.0))
            ri = int(math.ceil(r))
            for dx in range(-ri, ri + 1):
                for dz in range(-ri, ri + 1):
                    if dx * dx + dz * dz <= r * r and rnd.random() > 0.12:
                        if get(x + lean + dx, y, z + dz) is None:
                            put(x + lean + dx, y, z + dz, 'spruce_leaves')
    else:                                                   # 国槐
        h = h or rnd.randint(12, 16)
        for y in range(1, h):
            put(x, y, z, 'oak_log')
            if y < 4: put(x + 1, y, z, 'oak_log'); put(x, y, z + 1, 'oak_log')
        tips = []
        for k in range(5):
            a = k * 2 * math.pi / 5 + rnd.random()
            L = rnd.randint(6, 9)
            for t in range(L):
                px = x + int(round(math.cos(a) * t)); pz = z + int(round(math.sin(a) * t))
                put(px, h - 2 + t // 2, pz, 'oak_log')
            tips.append((x + int(math.cos(a) * L), h - 2 + L // 2, z + int(math.sin(a) * L)))
        tips.append((x, h + 2, z))
        for (tx, ty, tz) in tips:
            R = rnd.randint(5, 7)
            for dx in range(-R, R + 1):
                for dy in range(-3, 4):
                    for dz in range(-R, R + 1):
                        d = dx * dx + dz * dz + (dy * 1.7) ** 2
                        if d <= R * R and rnd.random() > 0.1 + d / (R * R) * 0.3:
                            if get(tx + dx, ty + dy, tz + dz) is None:
                                put(tx + dx, ty + dy, tz + dz, 'oak_leaves')
    # a stone planting bed
    for dx in range(-3, 4):
        for dz in range(-3, 4):
            put(x + dx, 0, z + dz, 'grass_block' if max(abs(dx), abs(dz)) < 3 else 'smooth_stone')
            if max(abs(dx), abs(dz)) == 3:
                put(x + dx, 1, z + dz, 'smooth_stone_slab[type=bottom]')
