*This project has been created as part of the 42 curriculum by hslim, ojamaled.*

# cub3D

## Description

Explore a 2D maze from a first-person perspective. The C engine casts one ray through each of the 1,024 screen columns, walks the map grid with the Digital Differential Analyzer (DDA) algorithm and projects the nearest wall onto a MiniLibX image. The player can turn, strafe, move diagonally and slide along walls.

[Read the code walkthrough and evaluation guide](docs/STUDY_GUIDE.md) for a worked ray, memory ownership, a source index and practice questions.

**Current scope.** Ordinary scenes use four solid wall colors. The parser reads all four texture paths, but only the three themed scenes load wallpaper, and they use the NO image on every wall. Four independently textured faces remain unfinished. The themed effects are compiled into the same executable.

## Instructions

Use a C compiler, Make, Bash, the math library and an X11 display. The repository includes libft and the X11 version of MiniLibX. On Debian or Ubuntu, install the development dependencies with the following command if needed.

```sh
sudo apt install build-essential libx11-dev libxext-dev
```

On macOS, install the Xcode command line tools and [XQuartz](https://www.xquartz.org/). Start XQuartz and use a terminal with a working DISPLAY. The Makefile checks the standard system paths and uses /usr/X11 for XQuartz.

Run from the repository root so relative texture paths resolve.

```sh
make
./cub3D maps/demo.cub
```

| Control | Action |
|---|---|
| W / S | Walk forward / backward |
| A / D | Strafe left / right |
| Left / right arrows | Turn |
| Escape or window close | Exit |

**Content warning.** The following maps contain sudden animated faces triggered by walking. Choose demo.cub to avoid them.

```sh
./cub3D maps/backrooms.cub
./cub3D maps/washrooms.cub
./cub3D maps/archive.cub
```

### Scene format

Give the executable one file ending in `.cub`. Place the six unique settings before the map, in any order. Use comma-separated RGB components from 0 to 255. Keep spaces in the grid and close each walkable area with walls. A blank row inside the grid is invalid.

```text
NO ./assets/rooms/backrooms.xpm
SO ./assets/rooms/washrooms.xpm
WE ./assets/rooms/archive.xpm
EA ./assets/rooms/backrooms.xpm
F 52,55,67
C 164,203,224

111111
100001
10E001
111111
```

A 1 is a wall, a 0 is floor and a space is void. Use exactly one of N, S, E or W to set the starting position and direction. The sample demonstrates the input syntax. The filename selects the themed renderer.

### Build and verification

| Command | Purpose |
|---|---|
| `make test` | Run the headless ray test on all four maps and print center hit X, Y and depth |
| `make clean` | Remove intermediate build products |
| `make fclean` | Also remove the executable and libft archive |
| `make re` | Rebuild from scratch |
| `norminette src includes libft tests` | Check project C sources and headers separately from upstream MiniLibX |

The headless test requires the build dependencies but no running display. It uses a memory buffer and skips MLX initialization and room effects. For interactive checks, cover and restore the window, hold two movement keys, release them, then test both exit paths in separate runs.

## Resources

- [Lode Vandevenne’s raycasting tutorial](https://lodev.org/cgtutor/raycasting.html) covers camera geometry, grid traversal and texture sampling. Our grid uses row-first indexing.
- [MiniLibX events](https://harm-smits.github.io/42docs/libs/minilibx/events.html) and the [bundled library header](minilibx/mlx.h) describe input callbacks and image access.
- [42 Norminette](https://github.com/42School/norminette) checks C style. The project subject defines the submission requirements.

### AI assistance

OpenAI Codex helped explain raycasting, review the two branches, integrate parsing, implement and refactor the renderer, controls and room effects, generate themed maps and wallpaper, and write tests and documentation. It also helped run build, sanitizer, memory and Norm checks. The walkthrough describes the implementation and the remaining limitations for peer review.
