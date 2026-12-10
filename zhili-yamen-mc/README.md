# 直隶总督署 Zhili Governor-General's Office — Minecraft Bedrock worlds

Two versions:

- **`直隶总督署 XL.mcworld` (large, detailed)**: about 4 blocks per metre, 716 × 1020 blocks inside the walls, 3 million placed blocks. Built by `xl/plan.py` from the parts in `xl/parts.py` and `xl/more.py`. Previews in `preview-xl/`.
- **`直隶总督署 Zhili Yamen.mcworld` (small)**: about 1.5 blocks per metre. Built by `build.py`. Previews in `preview/`.

## The large version

Every hall is drawn from real construction parts rather than plain blocks:

- **Columns and walls:** round red columns on stone bases (柱础); gable walls with a dark lower course (下碱), carved corbels (墀头) and a 博缝 band under the roof edge.
- **Doors and windows:** 隔扇 doors and 槛窗 windows with lattice (步步锦-style) over white paper, skirt panels (裙板) and 绦环板, over brick sill walls (槛墙).
- **Paint:** 旋子彩画 on the beams (箍头 bands, 找头 rosettes, a long 枋心) in blue and green, red 垫板, red-and-gold 雀替 brackets, painted coffered ceilings (天花).
- **Roofs:** a curved 举折 profile; rows of 筒瓦 tube tiles over 板瓦 pan tiles; rafters and painted rafter ends under the eave; a layered main ridge with 正吻 at both ends; verge ridges (垂脊) with 垂兽 and small beasts.
- **Platforms:** 台基 with 陡板 and 阶条石, steps with sloping 垂带 slabs; the great hall has a terrace (月台) with a white stone balustrade and three flights of steps.
- **Plaques:** characters drawn in gold blocks from the WenQuanYi font, kept only where they are large enough to read: 直隶总督部院 (大门), 公生明 (戒石坊), 恪恭首牧 (大堂), 退思堂 (二堂). The smaller plaques were taken off.
- **Gates:** the 大门 and 仪门 keep their central doors shut (vermilion leaves with gold studs, knockers, 门簪 and drum stones); you go in through the side bays and the 角门, as visitors did.
- **Interiors:** the great hall and second hall have a 海水朝日 screen, a dais, the 公案 desk and chair; the great hall also has 肃静 / 回避 boards and weapon racks.
- **Grounds:** street with 辕门 at both ends, a 照壁 with a carved centre, flagpoles with 斗, stone lions on pedestals, 八字墙; old cypresses and locust trees, bronze vats, a rear garden with ponds, a zigzag bridge, a waterside hall, pavilions, rockeries and flowers; east and west routes of courtyard houses, two with gardens.

Rebuild: `python3 xl/plan.py <arnis binary> <output dir>` (Arnis built as below). `ARNIS_STREAM_TO_DISK=0` is set by the script: Arnis otherwise flushes Java regions before the extra blocks are stamped (Bedrock is not affected).

## Finer details

- 什锦窗: square, octagonal and fan-shaped lattice windows in the courtyard walls (114 of them).
- 十字甬路: stone paths from the axis walk to the side halls.
- A bronze incense burner with smoke (a campfire in the bowl) before the 大堂 and the 二堂.
- 上马石 by the gate and 拴马桩 hitching posts along the street.
- Weeping willows by the ponds; stone tables and stools in the pavilions; water in the bronze vats.
- Weathering: a few cracked and mossy bricks low on the walls.

## Night (`直隶总督署 XL 夜景.mcworld`)

The same build as the XL world, locked at early night (time 14500, daylight cycle off). Both XL worlds have:

- every 宫灯 lit (a shroomlight core inside red stained glass), under the eaves and down the middle of every hall;
- window paper made of white stained glass, so lamplight inside the halls shows through the lattice;
- 277 stone lanterns (石灯) along the axis walk, the lanes, the side-court paths, the street and in the gardens;
- lanterns in the garden pavilions.

Night previews (`preview-xl/8-10`) come from a block-light simulation (light level 15 at each source, minus one per block, as in Minecraft), not from the game.

## The small version


`直隶总督署 Zhili Yamen.mcworld` is a Minecraft Bedrock Edition world (iPad, Android, Windows): open the file on the device and Minecraft imports it. You spawn on the street in front of the main gate, at noon.

A free interpretation of the Qing provincial yamen in Baoding, Hebei, at about 1.5 blocks per metre (the compound is 232 × 356 blocks). Layout and proportions follow descriptions of the site and the usual Qing official style; it is not a survey.

- **Street front:** screen wall (照壁), east and west archways (辕门), two flagpoles, stone lions, splayed walls.
- **Central axis:** 大门 → 仪门 with side gates → 戒石坊 (公生明 arch) → 大堂 on a three-step platform with a terrace (月台) → 二堂 → 内宅门 (垂花门) → 官邸 → 上房 → rear garden.
- **Details:** hard-gable (硬山) roofs that curve in half-block steps, main ridges with end ornaments (吻兽), verge ridges, bracket sets (斗拱) under the eaves, blue-green painted beams, red columns, lattice doors and windows, plaques, lanterns, bronze vats, old cypresses and locust trees.
- **Interiors:** the great hall and the second hall have a painted screen, desk and chair.
- **East and west routes:** courtyard houses (side offices, secretaries' courts), each with its own hanging-flower gate, plus two garden courts with ponds and pavilions.
- **Rear garden:** two ponds, a zigzag bridge, a waterside hall (水榭), two pavilions, rockeries, flower beds and winding paths.

`preview/` holds renders of the block list from a small Three.js voxel renderer, not in-game screenshots.

## Rebuild

1. Build [Arnis](https://github.com/louis-e/arnis) at commit `d7a1915619c334dce8c66eeb560275c9a93e5578` with `../petaling-street-mc/arnis-extra-blocks.patch` applied (`cargo build --release --no-default-features`).
2. `python3 build.py <arnis binary> <output dir>` (set `ALSO_JAVA=1` to also write a Java world).
