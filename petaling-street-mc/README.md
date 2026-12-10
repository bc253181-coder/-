# 茨厂街 Petaling Street — Minecraft Bedrock world

`Petaling Street.mcworld` is a Minecraft Bedrock Edition world (iPad, Android, Windows): open the file on the device and Minecraft imports it.

- Hand-drawn, approximate layout of Petaling Street, Kuala Lumpur: Jalan Petaling night market (paifang gates, green canopy, stalls, red lanterns), shophouse rows, Guan Di Temple, Sri Mahamariamman Temple (gopuram), Central Market and the Klang River. Street positions are approximate, not surveyed.
- Creative mode; it starts in the evening, spawning just outside the north gate.
- `preview/`: renders of the world (not in-game screenshots).

## Rebuild

1. Build [Arnis](https://github.com/louis-e/arnis) at commit `d7a1915619c334dce8c66eeb560275c9a93e5578` with `arnis-extra-blocks.patch` applied (`cargo build --release --no-default-features`). The patch adds the `ARNIS_EXTRA_BLOCKS` block list.
2. `python3 build.py <arnis binary> <output dir>`
