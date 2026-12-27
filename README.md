*This project has been created as part of the 42 curriculum by hslim, ojamaled.*

# cub3D

## Description

Explore a 2D maze from a first-person perspective. The C engine casts one ray through each of the 1,024 screen columns, walks the map grid with the Digital Differential Analyzer (DDA) algorithm and projects the nearest wall onto a MiniLibX image. The player can turn, strafe, move diagonally and slide along walls.

[Read the code walkthrough and evaluation guide](docs/STUDY_GUIDE.md) for a worked ray, memory ownership, a source index and practice questions.

Each scene loads four XPM files. The wall face determines which one appears. The Backrooms maze uses stained yellow wallpaper with chevrons on north faces, diamonds on south faces, striped vents on west faces and torn paper on east faces. Look closely through the vents. The other maps use stone tiles that have compass letters and a small right-pointing mark to help check orientation.

## Instructions

Use a C compiler, Make, Bash, the math library and an X11 display. The repository includes libft and the X11 version of MiniLibX. On Debian or Ubuntu, install the development dependencies with the following command if needed.

```sh
sudo apt install build-essential libx11-dev libxext-dev
```

On macOS, install the Xcode command line tools and [XQuartz](https://www.xquartz.org/). Start XQuartz and use a terminal with a working DISPLAY. The Makefile checks the standard system paths and uses /usr/X11 for XQuartz.

Run from the repository root so relative texture paths resolve.

```sh
make
./cub3D maps/backrooms.cub
```

| Control | Action |
|---|---|
| W / S | Walk forward / backward |
| A / D | Strafe left / right |
| Left / right arrows | Turn |
| Escape or window close | Exit |

### Check the four wall faces

Run `./cub3D maps/compass.cub` and rotate in place. The player starts looking north at the **south face** of the wall ahead. Turning clockwise shows S, W, N, E in order. The letters should remain readable and the small marks should point right. Use `./cub3D maps/gallery.cub` for an irregular map with void spaces.

### Scene format

Give the executable one file ending in `.cub`. Place the six unique settings before the map, in any order. Use comma-separated RGB components from 0 to 255. Keep spaces in the grid and close each walkable area with walls. A blank row inside the grid is invalid.

```text
NO ./assets/walls/north.xpm
SO ./assets/walls/south.xpm
WE ./assets/walls/west.xpm
EA ./assets/walls/east.xpm
F 52,55,67
C 164,203,224

111111
100001
10E001
111111
```

A 1 is a wall, a 0 is floor and a space is void. Use exactly one of N, S, E or W to set the starting position and direction. Use a readable XPM file for each path. The supplied files use quoted XPM records and RGB palettes. Texture dimensions may differ.

### Build and verification

| Command | Purpose |
|---|---|
| `make test` | Check all four maps, print center hit X, Y and depth, then test malformed inputs and a two-character palette |
| `make clean` | Remove intermediate build products |
| `make fclean` | Also remove both executables and libft archive |
| `make re` | Rebuild from scratch |
| `norminette src includes libft tests` | Check project C sources and headers separately from upstream MiniLibX |

### Optional jumpscares

Both builds include wall collisions. The default executable has no jumpscares. The bonus adds a silent animated face that rushes toward the camera on **any map**. It uses the same map format.

```sh
make bonus
./cub3D_bonus maps/backrooms.cub
```

Hold W from the starting position for about two seconds to see the first encounter. Only walking counts. You can still move, turn or quit during the animation. Run `./cub3D maps/backrooms.cub` for the regular version again. Both executables can coexist.

The headless test checks scene parsing, palette keys and pixel rows, then renders synthetic textures into a memory buffer. It needs the build dependencies and runs without an X11 display. For interactive checks, cover and restore the window, hold two movement keys, release them, then test both exit paths in separate runs.

## Resources

- [Lode Vandevenne’s raycasting tutorial](https://lodev.org/cgtutor/raycasting.html) covers camera geometry, grid traversal and texture sampling. Our grid uses row-first indexing.
- [MiniLibX events](https://harm-smits.github.io/42docs/libs/minilibx/events.html) and the [bundled library header](minilibx/mlx.h) describe input callbacks and image access.
- [42 Norminette](https://github.com/42School/norminette) checks C style. The project subject defines the submission requirements.

### AI assistance

OpenAI Codex helped explain raycasting, review the two branches, integrate parsing, implement and refactor the renderer, controls and cleanup, generate directional wall art and sample maps, adapt the optional encounter, and write tests and documentation. It also helped run build, sanitizer, memory and Norm checks. The walkthrough covers implementation details and peer-review questions.
