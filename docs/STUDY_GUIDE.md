# cub3D study guide and oral defense

**hslim & ojamaled · 42 cub3D · Subject version 12.0**

Start with the question **“Why is this pixel this color?”** Answering it takes you through the whole project, from reading a file to choosing a wall and writing a pixel. Then ask **“Who releases every resource if the next operation fails?”** That covers the other half of the defense.

| Time available | Study route |
|---|---|
| 15 minutes | Draw the camera in section 3, reproduce the pixel below, then explain the shutdown path in section 8. |
| 60 minutes | Spend 15 minutes each on parsing, geometry, rendering and a mock defense. Swap roles halfway through each topic. |
| One evening | Work through the five sessions, run the labs in section 14, and repeat any question you could only answer by reading. |

**Find a topic** · [Program](#1-program-structure) · [Parser](#2-parsing-and-validation) · [Camera](#3-coordinates-direction-and-camera) · [DDA](#4-dda-from-first-principles) · [Pixels](#5-from-wall-depth-to-pixels) · [Movement](#6-input-movement-and-collision) · [Textures](#7-verify-texture-orientation) · [Memory](#8-ownership-and-error-handling) · [Tests](#9-verification-and-debugging) · [Questions](#startup-parsing-and-ownership) · [Live edits](#11-live-modification-practice) · [Bonus](#12-backrooms-and-the-optional-encounter) · [Foundations](#13-foundations-and-tradeoffs) · [Labs](#14-practice-labs) · [Final review](#15-final-review)

## Follow one pixel all the way through

Run `./cub3D maps/compass.cub`. Leave the player still. Predict the color of **screen pixel (640, 384)**. Coordinates start at zero. Use the original [scene](../maps/compass.cub) and [south texture](../assets/walls/south.xpm).

```text
      x → 0   1   2   3   4
 y ↓    +---+---+---+---+---+
  0     | # | # | # | # | # |
        +---+---+--*+---+---+   * hit (2.7475, 1)
  1     | # |   | / |   | # |
        +---+---+/--+---+---+
  2     | # |   | N |   | # |   N player (2.5, 2.5)
        +---+---+---+---+---+
  3     | # |   |   |   | # |
        +---+---+---+---+---+
  4     | # | # | # | # | # |
        +---+---+---+---+---+
```

1. **Parse.** The N at row 2, column 2 becomes floor. The player faces (0, −1) and the camera plane is (0.66, 0). The SO path selects south.xpm.
2. **Aim.** Column 640 gives 2 × 640 / 1024 − 1 = 0.25. Add one quarter of the plane to the direction. The ray is (0.165, −1).
3. **Walk the grid.** The first X crossing is 0.5 / 0.165 ≈ 3.03. The first Y crossing is 0.5. The ray enters floor (2, 1), then reaches wall (2, 0) at t = 1.5. The wall cell index is 0 along Y, while the actual surface lies on y = 1.
4. **Select the face.** A negative Y step hits a south-facing surface. Its horizontal coordinate is 2.5 + 1.5 × 0.165 = 2.7475. The fractional part gives floor(0.7475 × 96) = **71**. This face needs no flip.
5. **Project.** The stripe is 768 / 1.5 = 512 pixels high. Rows 128 through 639 are visible. At y = 384 the sample is floor((0.5 / 512 + 0.5) × 96) = **48**.
6. **Decode.** After the XPM header and 26 palette entries, take character 71 of pixel row 48. The symbol is `1`. Its palette entry is `1 c #2f140d`. Here the character 1 represents a color. In the map it represents a wall.
7. **Store.** With a 4096-byte frame stride, the destination offset is 384 × 4096 + 640 × 4 = **1,575,424 bytes**. The expected RGB value is **0x2F140D**. MLX presents the completed image.

**Try changing one number.** At column 512, the X component becomes zero. X crossings are infinitely far away. You hit the same wall at the same depth but sample texture column 48. This explains why a flat wall can stay level while the picture changes across it.

Use this guide with the source open. Follow one input through the program before memorizing function names. The worked examples use this checkout's 1024 × 768 screen, downward-positive Y axis and 0.66 camera plane.

## A five-session reading plan

| Session | Time | Follow the data | What you should be able to explain |
|---|---:|---|---|
| 1 | 35 min | main → parser → grid | How a character becomes a centered player and who frees each allocation |
| 2 | 45 min | camera → one ray → DDA | Which cell the ray enters next and how to recover depth |
| 3 | 35 min | wall → pixel → MLX | Why a distant stripe shrinks and how a clipped texture stays aligned |
| 4 | 30 min | key → frame → collision → turn | What happens between pressing W and releasing it |
| 5 | 35 min | failure paths → tests → oral defense | How to distinguish a malformed map, a rendering error and a leak |

### A 30-second introduction

We store the maze as rows of characters and place the player at the center of a floor tile. For each screen column, we use a direction vector and a perpendicular camera plane to construct a ray. We visit grid boundaries in order until the ray enters a wall. Its forward depth determines the stripe height. We draw all stripes into one image, show that image, and update the camera when keys are held.

## 1. Program structure

Start at [main.c](../src/main.c) and [cub3d.h](../includes/cub3d.h). Read the structure declarations before following the pointers.

| Type | What it holds | Lifetime |
|---|---|---|
| t_game | MLX context, window, frame, textures, config, map, player, keys, timing and temporary lines | Local variable in main, passed by pointer while the event loop runs |
| t_config | Four owned texture path strings and two packed RGB values | Paths released during cleanup |
| t_map | Owned, null-terminated row array, width and height | After parsing until shutdown |
| t_player | Floating-point position, forward direction and camera plane | Updated by movement and turning |
| t_ray | Two direction components, integer cell, crossing times, increments, step signs, side and depth | Reused for each screen column |
| t_img | MLX image handle, borrowed pixel address, dimensions, bits per pixel, stride and endian flag | Destroy the MLX image once |

In C, `game.player` reads a member of a structure. `game->player` means `(*game).player` when game is a pointer. Passing `&game` lets callbacks update the original object. It stays valid while main waits inside mlx_loop. A copy such as `old = game->player` saves the previous six numbers for measuring actual displacement.

```text
main
  ft_bzero → argument check → load_scene
  init_graphics → load_textures → render_frame
  setup_hooks → mlx_expose_hook → present_frame → mlx_loop
    key_press → update_frame → turn_player / move_player
              → render_frame → display image
    expose → present_frame
    Escape or close → close_game → mlx_loop_end
  free_game → return 0
```

Zero initialization makes every unallocated pointer NULL. An error anywhere in loading can therefore use the same cleanup code. The color fields later become −1 because zero is a valid color. MLX setup comes after scene validation, so most invalid inputs fail without opening a window.

### Build path

The [Makefile](../Makefile) transforms each relative C name in SRC into an object under obj/. The pattern rule creates the parent directory, includes the headers and compiles with -Wall -Wextra -Werror. Linking combines project objects, libft, MLX, Xext, X11 and libm. A header change rebuilds the project objects. The library rules build missing archives and track libft source and header changes. Run make re after editing MiniLibX. The bonus target links a separate cub3D_bonus executable. It replaces events/update.o with the two bonus objects. Each executable has exactly one update_frame function.

## 2. Parsing and validation

### From bytes to lines

1. [check_extension](../src/parsing/check_file.c) examines the basename after the final slash. A bare .cub is too short. The suffix must match exactly.
2. [read_file](../src/parsing/read_file.c) calls [read_text](../src/parsing/read_text.c), which opens the file and always closes it after read_all. The buffer grows by doubling capacity. Each growth copies only the bytes already read. Embedded NUL bytes and read failures cause an error.
3. count_lines and line_len allow split_lines to preserve empty lines between rows. A terminal newline does not manufacture another map row. ft_calloc gives the pointer array a NULL sentinel. If a substring fails, free_split can safely stop at the first unfilled slot.
4. The original buffer is freed after splitting. The strings in game->lines are independent allocations.

### Six settings

[parse_elements.c](../src/parsing/parse_elements.c) skips blank lines, dispatches matching prefixes and returns the index where the map should begin. set_texture trims surrounding spaces, rejects empty paths, internal spaces and duplicates, and stores the new string in the appropriate slot. A parsed path alone does not prove a file is readable. The current load behavior is described in section 5.

[parse_color.c](../src/parsing/parse_color.c) advances a shared index across three unsigned decimal components. read_number checks digits, the expected comma or end of string and the maximum 255. parse_rgb packs red into bits 16–23, green into 8–15 and blue into 0–7.

```c
(r << 16) | (g << 8) | b
```

For the demo floor, 52,55,67 becomes 0x343743. A duplicate F can still be recognized when the first F is black because set_color checks against −1.

### Build the map

[scene.c](../src/parsing/scene.c) combines the parser and player setup. build_grid counts rows and takes the longest width. copy_row allocates width + 1 bytes, fills the visible part with spaces and preserves the final zero byte. A short row therefore has void on its right. Every grid row is allocated separately from the original file lines.

spawn records the one player, places it at the center and replaces its letter with '0'. A second marker finds a nonzero direction and fails. A missing marker leaves both direction components zero. check_enclosure examines every floor tile, including disconnected areas. A tile on the outer border or touching a space above, below, left or right is invalid. Short-circuit evaluation checks the border first, protecting the neighbor reads. The test is cardinal, so diagonal corner behavior also needs a ray test.

When build_grid succeeds, load_scene releases game->lines and resets it to NULL. The map and texture paths survive because they own their copies.

## 3. Coordinates, direction and camera

An array of strings is indexed **grid[y][x]**. First choose the row, then the character. Positions and direction pairs are written **(x, y)**. If grid[3][2] contains W, the tile spans x from 2 to 3 and y from 3 to 4. The player starts at (2.5, 3.5). A cast to int identifies the tile for nonnegative positions. A negative float truncates toward zero, so check bounds before relying on casts outside the map.

| Spawn | Forward (dx, dy) | Camera plane | Screen right |
|---|---|---|---|
| N | (0, −1) | (0.66, 0) | East |
| E | (1, 0) | (0, 0.66) | South |
| S | (0, 1) | (−0.66, 0) | West |
| W | (−1, 0) | (0, −0.66) | North |

A unit direction has length 1. Rotating it clockwise by 90° in this coordinate system gives (−dy, dx). Multiply by 0.66 to obtain the plane vector. Its dot product with the forward vector is zero. The horizontal view angle is 2 × atan(0.66), about 66.85°. If changing this value, update both spawn and turn_player so the first turn preserves the same view.

### One ray per column

[init_ray.c](../src/raycasting/init_ray.c) uses

```c
camera_x = 2.0 * x / WIN_WIDTH - 1.0;
ray_dir_x = dir_x + plane_x * camera_x;
ray_dir_y = dir_y + plane_y * camera_x;
```

Multiplication and division happen before subtraction. The 2.0 keeps the division in floating point. x is a pixel coordinate. camera_x is the signed fraction along the plane. For an east-facing player the values are

| Pixel x | camera_x | Ray (rx, ry) |
|---:|---:|---|
| 0 | −1 | (1, −0.66) |
| 256 | −0.5 | (1, −0.33) |
| 512 | 0 | (1, 0) |
| 768 | 0.5 | (1, 0.33) |
| 1023 | 0.998046875 | (1, 0.6587109375) |

The player stays still while the renderer visits the columns. The ray equation is P(t) = position + t × ray. Parameter t is a scale along this vector. It is independent of the seconds used to move the player.

## 4. DDA from first principles

Start with [init_step_x and init_step_y](../src/raycasting/init_ray.c), then read [cross_boundary and perform_dda](../src/raycasting/dda.c).

| Quantity | Calculation for one axis | Meaning |
|---|---|---|
| map | integer part of positive position | Cell occupied now |
| step | −1 for negative velocity, +1 otherwise | Neighbor index change |
| delta_dist | abs(1 / component) | Increment in t needed to move one tile on this axis |
| side_dist for positive component | (map + 1 − pos) × delta | First boundary time |
| side_dist for negative component | (pos − map) × delta | First boundary time |
| zero component | Both distances set explicitly to infinity | That axis cannot win against a finite time |

The next event is whichever side_dist is smaller. After crossing it, add its delta and change only that map coordinate. A negative direction changes the step sign. Its distance remains positive. X crossings are vertical grid lines and Y crossings are horizontal. At an exact tie this code chooses Y because the X branch uses a strict less-than comparison.

### Worked trace with a negative step

Consider a player at (3.5, 3.5) and a ray (0.5, −1). Put a wall at grid[2][4] and floor at grid[2][3]. The next vertical line is x = 4, and the next horizontal line is y = 3.

- X step is +1, delta is 2 and first crossing time is 0.5 × 2 = 1.
- Y step is −1, delta is 1 and first crossing time is 0.5 × 1 = 0.5.

| Before (X, Y) | Winner | Saved t | New cell (x, y) | Next times | Result |
|---|---|---:|---|---|---|
| (1, 0.5) | Y | 0.5 | (3, 2) | (1, 1.5) | Floor |
| (1, 1.5) | X | 1 | (4, 2) | (3, 1.5) | Wall |

The hit point is (4, 2.5). The returned side is 0. cross_boundary saves the winning time **before** incrementing it. An alternative derivation uses 3 − 2 = 1 after the update. Subtracting again in this implementation would be a bug. perform_dda returns 1 on wall and 0 on void or out-of-bounds, so there is no separate hit variable.

### Why the wall stays straight

The dot product of the forward unit vector and the ray is 1 + camera_x × 0 = 1. Therefore the forward component of t × ray is t. This is why saving t gives perpendicular depth. Normalizing every ray would change that relationship. Using its Euclidean travel length would make a flat wall look farther away at the edges.

### Trace a real map

In [demo.cub](../maps/demo.cub), the spawn is (2.5, 4.5) facing east. Column 512 has ray (1, 0), so Y time is infinite. X crossings are 0.5, 1.5, 2.5 and so on. At x = 11 the wall is hit with depth 8.5. The test prints **11 4 8.50** in X, Y, depth order.

## 5. From wall depth to pixels

### Wall projection

[render_frame](../src/render/render.c) paints the background and repeats init_ray, perform_dda and the selected wall routine once per column. A ray escaping the grid is treated as an error. [fill_frame and put_pixel](../src/render/image.c) work on CPU-accessible memory. Only the finished frame is presented to X11.

For a wall of unit height the projection model is H / depth. draw_wall tests pixel centers at y + 0.5. The first row is ceil((H − height − 1) / 2), and the exclusive end is ceil((H + height − 1) / 2). Clamp to the visible frame. Rows 256 through 511 give 256 pixels.

| Depth | Geometric height | Visible interval at H = 768 |
|---:|---:|---|
| 0.75 | 1024 | [0, 768) after clipping |
| 1 | 768 | [0, 768) |
| 3 | 256 | [256, 512) |
| 8.5 | 90.35 | [339, 429) for the demo center |

Clipping protects the screen edges. Collision protects player movement. A wall can fill the screen while the player is still outside it.

wall_face uses the crossed axis and step sign. The outward face is opposite the ray's travel along that axis.

| side | step | Visible wall face | Texture / reverse columns? |
|---|---|---|---|
| 0 | X positive | West | WE / no |
| 0 | X negative | East | EA / yes |
| 1 | Y positive | North | NO / yes |
| 1 | Y negative | South | SO / no |

### Memory layout

MLX creates the image. mlx_get_data_addr supplies the address, bits per pixel, bytes between row starts and byte order. For the supported 32-bit format, the byte offset is `y * line_len + x * 4`. With stride 4096, pixel (3, 2) begins at byte 8204. Padding may change the stride. The code accepts 32-bit buffers and assumes a compatible native packed pixel ordering. It does not implement pixel conversion for other layouts.

### Directional XPM sampling

[load_textures](../src/render/textures.c) loads NO, SO, WE and EA into independent image slots. [valid_xpm](../src/parsing/xpm.c) checks quoted records and dimensions. [check_palette](../src/parsing/palette.c) stores a pointer to each color key in a temporary hash table. On a collision it checks the next slot, wrapping at the end. It rejects duplicate keys, malformed hex colors, incorrect row lengths and pixels with no matching color. The keys point into the file buffer, so only the table and file buffer need freeing before MLX decodes the texture. A failed load uses the common error path. All names go through the same renderer.

1. wall_column computes the position along the hit face. For a vertical face, use pos_y + depth × ray_dir_y. For a horizontal face use pos_x + depth × ray_dir_x.
2. Subtract floor(hit) to obtain the fraction inside the tile. In our earlier trace, hit Y is 2.5. Its fraction 0.5 selects column 64 in a 128-wide image.
3. draw_wall keeps the original floating-point height h, even if it exceeds the window. It clips only the visible row iteration. sample maps the center of each screen pixel to a texture row with `((y + 0.5 − H/2) / h + 0.5) × textureHeight` and clamps the index.
4. At depth 0.75, h is 1024 and the original wall starts at −128. The visible top row samples about one eighth of the way down the texture. Restarting at texture row zero would stretch the visible portion.
5. The selected image supplies its own dimensions and byte stride. Moving screen-right increases map Y when facing east, and decreases it when facing west. When facing south, moving screen-right decreases map X. Reverse the horizontal sample with width − 1 − column on east-facing and north-facing wall surfaces.

## 6. Input, movement and collision

[hooks.c](../src/events/hooks.c) maps X11 symbols to six small array indices. XK_w is a key symbol. KEY_W is slot 0 in keys. Using the symbol as the index would exceed the array.

| Event | Registration | Result |
|---|---|---|
| Key press | Event 2, mask 1 shifted left 0 | Mark the slot held and install update_frame. Escape requests shutdown. |
| Key release | Event 3, mask 1 shifted left 1 | Clear that slot so the next update stops applying it. |
| Focus lost | Event 10, mask 1 shifted left 21 | Clear all slots so a release in another window cannot leave movement stuck. |
| Expose | mlx_expose_hook | Present the cached image after restoring the window. |
| Window close | Event 17 hook in this MLX | Request the same shutdown as Escape. |

The event number and event mask serve different purposes. The number chooses a callback slot and the mask selects which events X11 delivers. The bundled MLX translates the window manager's close request through its destroy hook.

### Follow a held W key

In [update.c](../src/events/update.c), update_frame first checks the key array. With no held keys it clears last_frame and removes the loop callback. MLX continues waiting for events. This avoids rendering a stationary view continuously. While keys are held, frame_time returns zero until roughly 1/60 second has elapsed. This limits drawing frequency without sleeping the loop.

[move.c](../src/events/move.c) contains frame_time and advance_player. gettimeofday supplies seconds and microseconds. Divide microseconds by 1,000,000.0. The first active frame and a backward clock jump use 1/60 second. A long pause is capped at 0.05 seconds. At 3 tiles per second the largest movement step is 0.15 tile. At 2 radians per second the largest turn is 0.1 radians.

```text
forward = W − S
right   = D − A
dx      = (forward × dir_x − right × dir_y) × distance
dy      = (forward × dir_y + right × dir_x) × distance
```

Facing east makes W increase X and D increase Y. Opposite keys cancel. Holding W and D gives a vector of length √2, so the code divides the step by √2. At 60 updates per second the intended combined distance is 0.05 tile per update.

can_stand checks bounds before reading all four corners of a square with half-width 0.15. Each must be floor. move_player tries X first and Y second with the current X. If one direction is blocked, the other may succeed and the player slides. This is a discrete collision check. The small capped step matters because checking only the endpoint of a large jump could skip an obstacle.

### Turning without changing the field of view

```text
new_x = old_x × cos(angle) − old_y × sin(angle)
new_y = old_x × sin(angle) + old_y × cos(angle)
```

turn_player calculates both from the old components, normalizes with hypot and reconstructs the perpendicular plane. Positive angles look clockwise on a Y-down map. An east-facing player turned by π/2 should face south with a plane pointing west. Using an already-updated X to calculate Y distorts the rotation.

## 7. Verify texture orientation

Run maps/compass.cub. You start at (2.5, 2.5) facing north, looking at the south-facing wall 1.5 units away. Its projected height is 512 pixels. Look for S on red stone. Turn clockwise to see W on blue, N on teal and E on gold. The little mark under each letter points right. Walk close enough to clip the label, then back away. The texture should stay attached to the wall.

To isolate a bug, change only the NO and SO paths in a temporary copy. Only the north and south faces should swap. If the geometry changes, inspect map parsing. If the correct image is mirrored, inspect wall_column. If the image slides vertically, inspect sample and the unclipped height.

## 8. Ownership and error handling

Read [free.c](../src/cleanup/free.c) alongside [main.c](../src/main.c). For each pointer, identify who allocated it, what references it and which function ends its lifetime.

| Resource | Created by | Released by |
|---|---|---|
| Scene file descriptor | open in read_text | close after read_all, including a read failure |
| Temporary file buffer | malloc / grow | grow releases the old buffer, read_file or valid_xpm frees the result |
| Raw lines and individual strings | split_lines and ft_substr | free_split on success, partial failure or free_game |
| Texture path strings | ft_strtrim | free_game loops over four slots |
| Grid and independent padded rows | build_grid and copy_row | free_split in free_game |
| MLX texture and frame handles | mlx_xpm_file_to_image and mlx_new_image | mlx_destroy_image in free_graphics |
| Pixel addresses | Borrowed from an image handle | Released with the image, never separately freed by game code |
| Window | mlx_new_window | mlx_destroy_window |
| X11 display and MLX context | mlx_init | mlx_destroy_display followed by free of this X11 context |
| Headless test frame | ft_calloc in test_rays.c | Explicit free by the test because it has no MLX owner |

**Normal exit.** close_game unregisters the frame hook and requests mlx_loop_end. The callback returns while the display and window still exist. After mlx_loop returns to main, free_game destroys graphics, releases the four path strings and frees the grid and raw lines. Released owner pointers are cleared. The bundled loop can reach its last synchronization and hook check even during shutdown.

**Failure example.** If a second player is found in the third row, copy_row has already attached the row to the zero-initialized grid. error_exit writes Error and an explanation to stderr, calls free_game and exits with status 1. Unallocated row slots remain NULL. No graphics were created. If texture loading fails later, the same path also releases the existing frame, window and display.

**Library boundary.** The X11 variant here has mlx_destroy_display and mlx_loop_end. A different MLX port may expose a different lifetime model. Check the bundled [loop](../minilibx/mlx_loop.c) and [image destructor](../minilibx/mlx_destroy_image.c) before changing ownership.

## 9. Verification and debugging

Run these commands from the repository root.

```sh
make fclean
make
make
make test
norminette src includes libft tests
./cub3D maps/demo.cub
```

A second make should avoid relinking. [test_rays.c](../tests/test_rays.c) traces all 1,024 columns, checks each hit, validates XPM records and tests face selection and flips. The headless frame uses synthetic textures with padded rows. Use the real executable to check X11 events, the MLX decoder and the artwork.

| Scene | Center X | Center Y | Depth |
|---|---:|---:|---:|
| backrooms | 19 | 10 | 16.50 |
| demo | 11 | 4 | 8.50 |
| compass | 2 | 0 | 1.50 |
| gallery | 2 | 6 | 1.50 |

### Negative and interactive tests

Use copies when editing a scene. Expect a nonzero exit and an explicit Error line for each rejected file.

| Change | Expected result or diagnostic |
|---|---|
| No argument, two inputs, wrong extension or nonexistent file | Stop before creating a window |
| Reorder settings, include black RGB, leave off the final newline | Valid scene still loads |
| Duplicate F, remove SO, use 256, an empty component or a trailing comma | Element or RGB error |
| Add a second spawn, remove the only spawn or insert X | Invalid player count or character |
| Remove the wall next to the player or expose floor to padding | Open-map error |
| Put a blank row in the middle | Empty-row error |
| Give NO a missing file | Error after graphics initialization |
| Change only EA to a missing path | Clean failure after releasing the first three images |
| Hold W and an arrow, release, switch applications and return | Smooth combined movement, no stuck key |
| Stand close to a wall and turn by a full circle | No out-of-bounds access or widening view |
| Turn in compass.cub | All four labels read correctly |
| Escape and window close on separate launches | Both return normally and release graphics |

For Linux, repeat both exit paths and at least one parsing and one graphics failure with Valgrind. On macOS use Apple leaks. Inspect the stack of any reported loss before assigning it to application or library code.

```sh
valgrind --leak-check=full --show-leak-kinds=all --track-fds=yes ./cub3D maps/demo.cub
leaks --atExit -- ./cub3D maps/compass.cub
```

### Symptom to source

| Symptom | Inspect first |
|---|---|
| Left half of screen repeats one direction | Floating-point division in init_ray |
| Map appears transposed | grid[y][x] and the spawn indices |
| Straight wall curves | Normalization of the ray or use of Euclidean length |
| Wall grows behind you | Step signs and saving depth before the increment |
| Image has diagonal streaks | Byte stride, bpp and row address |
| Texture stretches near the camera | Original projected height in sample |
| Movement depends on computer speed | frame_time and conversion of microseconds |
| Game crashes on a failed load | Zero initialization, assignment of owned rows and cleanup order |

## 10. Mock defense • 40 questions with model answers

Cover the answer column. Take turns choosing a question and ask the speaker to point to the corresponding function. Both partners should be able to explain the parser and engine.

### Startup, parsing and ownership

| # | Question | Answer |
|---|---|---|
| 1 | Why zero the whole game? | Cleanup may run before initialization finishes. NULL pointers identify resources that were never acquired. |
| 2 | Why do the colors start at −1? | Zero represents black. −1 lies outside the valid packed RGB range. |
| 3 | Why preserve empty lines? | They are allowed between settings and rejected inside the map. Dropping them would erase evidence of a broken map. |
| 4 | Why preserve leading spaces? | They locate irregular rows relative to each other. Trimming them shifts walls and can change enclosure. |
| 5 | Why allocate an extra row slot and byte? | The last pointer is NULL and the last byte in each row is NUL. They terminate different kinds of sequences. |
| 6 | What does parse_elements return? | An index into the raw lines where map processing begins, after six settings and optional blank lines. |
| 7 | What prevents two player starts? | The first marker sets a nonzero unit direction. A later marker triggers the duplicate check. |
| 8 | Why replace the spawn with 0? | The initial tile must behave like ordinary floor in collision checks and ray traversal. |
| 9 | Why does freeing lines leave the map valid? | copy_row allocated a separate string for each grid row. Texture paths were independently trimmed and allocated. |
| 10 | How do you catch a hole in an unreachable chamber? | Visit every floor cell, including cells disconnected from the player, and check borders and cardinal neighbors. |

### Geometry and DDA

| # | Question | Answer |
|---|---|---|
| 11 | What does grid[1][5] mean? | Row 1, column 5. The center is (5.5, 1.5). |
| 12 | Why does north have negative Y? | Screen and row indices grow downward. Moving up decreases the row. |
| 13 | Why is the plane perpendicular? | It spans the view across the forward direction. The dot product of (dx, dy) and (−dy, dx) is zero. |
| 14 | What happens when the plane grows? | The edge rays spread out and horizontal field of view increases. |
| 15 | Why use 2.0 instead of 2? | A floating-point operand keeps fractional values when dividing by the integer width. |
| 16 | What is special about column 512? | camera_x is zero so the ray is the forward direction. |
| 17 | Why choose the smaller side distance? | It is the earlier boundary on the same ray timeline. Picking the other can skip a wall. |
| 18 | Why take an absolute reciprocal? | One cell divided by component magnitude gives positive spacing. The sign belongs in step. |
| 19 | Why does a zero component get infinity? | No boundary of that axis will be crossed. Explicit initialization also avoids zero times infinity. |
| 20 | Can X win twice? | Yes. After updating X, its next crossing may still precede the pending Y crossing. |
| 21 | What happens on equal times? | The else branch picks Y. The next X crossing remains at that same parameter if the Y cell is open. |
| 22 | Why check bounds when the grid was validated? | A defensive check prevents an invalid index from becoming an invalid memory access if assumptions change. |
| 23 | Why is there no final delta subtraction? | cross_boundary saves the old side distance before adding delta. |
| 24 | What is the traversal cost? | Each step advances one cell monotonically. Per ray the upper bound scales with map width plus height. Pixel filling adds work proportional to screen area. |

### Rendering and interaction

| # | Question | Answer |
|---|---|---|
| 25 | Why do walls shrink with distance? | Perspective projection scales apparent size by inverse forward depth. |
| 26 | Why preserve the original stripe height? | Clipping changes which part is visible. Texture sampling still needs the full scale. |
| 27 | What does side = 0 mean? | The last crossing was an X boundary. Hit Y provides the along-wall coordinate. |
| 28 | Which face is hit by a ray going east? | The wall's west-facing surface when crossing X positively. |
| 29 | Why use line_len? | It gives the byte stride including possible padding between rows. |
| 30 | Why present one image? | Updating CPU memory first avoids a separate X11 operation for every pixel. |
| 31 | Which image appears when moving due east and looking straight ahead toward the east? | The west-facing wall uses WE. The viewing direction determines the center ray. |
| 32 | How do press and release support simultaneous actions? | Each key updates its own flag. update_frame reads all flags together. |
| 33 | Why clear keys on focus loss? | A release may be delivered to another application. Clearing prevents continued motion. |
| 34 | Why use delta time? | It scales distance and angle by elapsed time. The cap prevents a large jump after a pause. |
| 35 | Why divide diagonal movement by √2? | Two perpendicular unit inputs have combined length √2. Normalization keeps speed consistent. |
| 36 | Why update X and Y separately? | A blocked component can be rejected while allowing motion parallel to the wall. |
| 37 | Why mirror a texture column? | For two faces, the along-wall coordinate decreases as screen X increases. Reversing the column keeps lettering upright and readable. |
| 38 | Why does Escape defer cleanup? | MLX may still access its context after dispatch. Ending the loop first leaves it valid until control returns. |
| 39 | What is the difference between a leak and an invalid read? | A leak loses ownership of allocated memory. An invalid read accesses memory outside its valid lifetime or bounds. One test cannot rule out both. |
| 40 | What does make test leave unverified? | The actual MLX decoder, live input and display require an X11 run. |

## 11. Live modification practice

| Requested change | Edit | Verify |
|---|---|---|
| Narrow the field of view | Replace 0.66 consistently in spawn and turn_player, preferably with one header constant | Turn once and check the view stays narrow |
| Slow the player by half | Change MOVE_SPEED from 3.0 to 1.5 | Hold W for the same interval and compare distance |
| Invert arrow rotation | Reverse the subtraction forming turn | Right now turns counterclockwise and movement follows the new view |
| Change just west-facing walls | Replace the WE path in a copy of demo.cub | Check the center wall at spawn |
| Inspect clipping | Approach the wall in compass.cub | The center of the letter remains visible as its edges go off screen |
| Explain a fourth texture load failure | Sketch a four-slot loader assigning each handle to the game as it succeeds | The existing free_graphics loop destroys previously loaded images and ignores NULL slots |

### Final rehearsal

1. One partner draws the camera and walks through the demo center hit with no laptop. The other verifies the result with make test.
2. Swap roles. Trace failures before parsing, halfway through a grid and during texture initialization. Name every owner still alive at each point.
3. Build from tracked files in a clean checkout, verify the four XPMs are present, then demonstrate a close and a failed launch.
4. Compare your target platform with this X11 build and repeat memory checks on the evaluation machine.

For the actual submission checklist, use the current campus subject and evaluation sheet. These practice questions are derived from this codebase.

## 12. Backrooms and the optional encounter

The [Backrooms maze](../maps/backrooms.cub) is an ordinary scene. Its four XPM paths, ceiling color and carpet color are read by the same parser as every test map. Face east at spawn and the center ray hits the west face at (19, 10), 16.5 tiles away. The striped wall with the grille belongs to WE. The eyes inside the grille are static pixels.

With `make bonus`, [encounter_bonus.c](../src/bonus/encounter_bonus.c) saves the old player position, runs the same movement and collision checks, then subtracts `hypot(new_x - old_x, new_y - old_y)` from the remaining distance. Turning in place contributes zero. Walking into a wall contributes only the distance actually traveled before contact.

The first threshold is six tiles. At three tiles per second, hold W for about two seconds from spawn. The next intervals cycle through 12, 17 and 22 tiles. During each 0.88-second encounter, movement stays enabled and the distance counter pauses. The renderer paints the maze first, then [mask_bonus.c](../src/bonus/mask_bonus.c) supplies face pixels in coordinates relative to the growing mask. Outside the silhouette, the overlay darkens the maze.

**Why keep the loop hook after releasing W?** The timer still needs to expire. The last frame repaints the unobstructed maze before the idle hook disconnects. Escape and window close continue to use the shared shutdown path.

### How the face is drawn

[scare_bonus.h](../includes/scare_bonus.h) separates persistent state from per-frame calculations. The static `t_scare` survives calls. The local `t_effect` is recomputed each frame. A timer above zero keeps the effect active. With an initial encounter index of 2, the first increment modulo 3 selects kind 0.

Each pixel is translated relative to the face center and divided by the current size. As size grows, more screen pixels fall inside the same mathematical shape. The cubic term grows from 0 to 1 over 0.38 seconds. Size therefore grows from 34 to 462. Sine functions add sideways and vertical motion.

The mask uses squared distances for the eyes, absolute X for symmetry and parabolas for the mouth. A negative result means the pixel lies outside the painted shape. The renderer darkens the background with `(pixel >> 2) & 0x3f3f3f`. Shifting divides each channel by four, and the mask clears bits that crossed channel boundaries.

**Scope for the defense.** Both builds have collisions. The bonus draws a procedural screen-space animation. It has no world position or depth test, so a nearby wall cannot occlude it. Explain that distinction if asked about animated sprites. Minimap, interactive doors and mouse rotation are absent.

## 13. Foundations and tradeoffs

### C concepts you should be able to demonstrate

| Concept | Point to this example | Explain it aloud |
|---|---|---|
| Stack and heap | Local game in main, rows allocated in copy_row | The local object lasts until main returns. Each allocated row needs an explicit free. |
| Pointer and address | `&game`, `game->map`, `&game->map` | Pass the address to share mutations. The middle expression selects a member. The last takes its address. |
| Double pointer | `char **grid` and `char **p` in xpm_record | The first indexes row pointers. The second lets the callee advance the caller's cursor. Both have the same type. Their contracts differ. |
| Array decay | Passing game.keys to ft_memchr | A function sees a pointer. The caller supplies the byte count while the full array type is still known. |
| Static function | can_stand in move.c | Only this translation unit can refer to that function by name. |
| Static local | scare in encounter_bonus.c | One instance retains values between calls. Its name is local to the function. |
| Const pointer target | `const t_map *map` in perform_dda | The function cannot reassign map members through that pointer. Nested allocated rows still have their own pointer types. |
| Sentinel | NULL, NUL, −1, infinity | End of pointer array, end of string, unset RGB and unreachable axis each need a different sentinel. |
| Short-circuit evaluation | check_enclosure and read_all | In A or B, true A skips B. This protects neighbor indexing and avoids treating a failed read as a byte count. |
| Function pointer | mlx_loop_hook | Register the callback address and context now. MLX calls it later with that context. |
| Shallow copy | old = game->player | Six scalar values are copied independently. Copying the whole game would duplicate pointers and leave shared owners. |

**Quick exercise.** What changes if you assign the raw row address to the grid? At the end of load_scene, free_split releases those raw lines. The grid now contains dangling pointers. Rendering risks an invalid read and shutdown risks a second free. Independent copies also make padding shorter rows safe.

### File I/O, strings and parser states

Think in three phases. Before all six settings are available, blank lines are skipped and every other line must supply a new recognized setting. After the sixth, skip leading blank lines and reject another setting. Once the grid begins, every remaining line belongs to the map. A second newline after the final map newline creates an empty row and fails here.

- **Read contract.** A positive return value is the number of bytes obtained, which can be smaller than requested. Zero means end of file. A negative value means failure. The code appends its own NUL and rejects embedded NUL bytes so a hidden suffix cannot disappear during string handling.
- **Capacity and length.** Capacity is allocated space. Length is the bytes already stored. The initial 1025 bytes allow one 1024-byte read and a terminator. Doubling capacity makes the cumulative copying cost of growth linear in bytes read.
- **Two terminators.** For three rows of width five, the pointer array holds four slots. Each padded row holds six bytes. The fourth pointer is NULL. The sixth byte of each row is NUL. A character '0' has the printable digit value and means floor.
- **Color grammar.** For `F  0, 7,255`, consume digits, optional spaces and the required delimiter at each step. The packed result is 0x0007FF. In `F 0,7,255x`, the last delimiter must be the end of the string, so x causes rejection. Decode green with `(color >> 8) & 255`.
- **Whitespace.** This parser recognizes ordinary spaces in settings and the map. Tabs and carriage returns are not normalized. It rejects internal spaces in texture paths. Relative paths are resolved from the process working directory.
- **Grid closure.** A space indicates void. A wall can border it. A floor tile cannot share an edge with it. Checking every floor tile catches disconnected open rooms. A flood fill started only at the player would miss those rooms. The algorithm permits isolated enclosed rooms.

### How the palette lookup works

A quoted header `"2 1 2 2"` means two pixels across, one row, two colors, two characters per pixel. Here is a minimal example matching the regression test.

```text
"2 1 2 2",
"xy c #000000",
"xa c #ffffff",
"xyxa"
```

The row contains two keys, xy and xa. They share the first byte, so comparing only that byte would conflate them. The table has four slots. Starting at zero, each byte updates the hash by multiplying by 31 and adding the byte. For xy this gives 120 × 31 + 121 = 3841, slot 1 modulo 4. For xa it gives 3817, also slot 1. Comparing both bytes finds a different key, so xa continues to slot 2. Looking up xa later follows the same path.

**Collision versus duplicate.** A collision means two distinct keys want the same slot. Probe forward and wrap around. A duplicate means the same key is declared twice. Reject it. During pixel validation an empty slot means an undeclared key. The table has twice the color count, so a free slot remains available.

The project validates a subset of quoted XPM records with printable keys of one to four bytes. The checker validates hex lengths and digits. It accepts nonempty named values without checking every name against a color database. MiniLibX performs the actual decode. The temporary key pointers refer into the text buffer and expire with it.

### Geometry from first principles

**A point** describes a place. **A vector** describes a displacement. Subtract two points to get a vector. Add a displacement to a point to get a new point. A vector (3, 4) has length √(9 + 16) = 5. Normalizing divides by 5, giving (0.6, 0.8). This keeps direction and removes magnitude.

**The dot product** of (a, b) and (c, d) is ac + bd. With a unit first vector it measures signed distance along that direction. In this engine, forward (0.6, 0.8) and right (−0.8, 0.6) give −0.48 + 0.48 = 0. They are perpendicular. Multiplying right by 0.66 preserves that property.

**Field of view** comes from a right triangle. The forward leg has length 1 and the half-plane has length 0.66. Thus tan(half angle) = 0.66. To request 60°, choose tan(30°) ≈ 0.57735. Trigonometric C functions take radians, so convert degrees by multiplying by π/180.

**Perspective** follows similar triangles. Doubling the depth halves the projected height. For square pixels, the horizontal camera model gives a focal length of 1024 / (2 × 0.66) ≈ 775.76 pixels. This renderer uses 768 as its vertical scale, a close approximation at this resolution. If you change the aspect ratio, revisit both values to avoid distorting the walls.

**Raycasting and its limits.** One horizontal ray produces one vertical stripe because walls are upright, opaque and equal in height, and the camera stays level. The first solid cell hides every wall behind it on that ray. A transparent door or two stacked wall levels would require more information. World-space sprites could use an array storing the closest wall depth for each screen column.

### Costs and engineering choices

Let B be file bytes, R map rows, C maximum row width, W screen width, H screen height and K palette colors.

| Operation | Cost and reason |
|---|---|
| Read bytes | O(B) total copying with geometric growth. During a resize both buffers briefly coexist. |
| Split lines | In this libft, ft_substr calls ft_strlen on the full input for every line. With L lines this can take O(B × L). Passing known spans to a copying helper would avoid those rescans. |
| Store and validate grid | O(R × C) time and storage. Padding simplifies neighbor access but a single long row increases the cost of every row. |
| Palette | O(K) table space. Typical lookups take a few probes. A long cluster can require O(K) probes per key. |
| DDA | Each axis moves in one direction only. A ray takes at most O(R + C) crossings. The renderer reuses one ray structure. |
| One frame | O(W × H + W × (R + C)) worst case. Background and stripes touch pixels. Traversal visits cells. A tightly packed 1024 × 768 × 4 frame takes exactly 3 MiB. |

### Compiling, linking and testing

The preprocessor expands includes and macros. The compiler checks each translation unit, and the assembler produces object code. The linker resolves references between objects and libraries. A missing declaration is usually a compile problem. An undefined reference often means the implementation was omitted at link time. Two implementations of update_frame in one executable would give duplicate definitions.

Make compares targets with prerequisites. A missing object or a newer dependency triggers rebuilding. Phony targets describe actions. The re recipe waits for fclean before invoking a new make, so parallel builds cannot clean and compile the same objects at the same time. The clean rule skips MiniLibX cleanup before its generated Makefile exists.

The [negative test script](../tests/invalid.sh) creates a temporary directory under obj, changes one part of a scene, captures stderr and checks status 1, the first Error line and the expected reason. A crash fails the test even if it also produces output. The shell trap removes the fixtures. The ray test uses padded mock images and assertions. Its printed center coordinates are useful reference values, but the test does not compare every printed number with a hard-coded answer.

## 14. Practice labs

### Lab A · Catch a broken scene before graphics

From the repository root, run the following commands after building. Only a temporary copy is edited.

```sh
mkdir -p obj
sed 's/10N01/10N 1/' maps/compass.cub > obj/open.cub
./cub3D obj/open.cub
echo $?
```

**Prediction.** The player is converted to floor, and its east neighbor is void. Expect Error, Map is open, and status 1. Name the allocations already present. Now replace the sed expression with `s/10N01/10E01/`. The same cell should start facing east. Which letter appears? W.

### Lab B · Derive an oblique ray

Stay in compass.cub facing north. Set x = 0 on paper. Before reading the answer, calculate both first crossings, list every visited cell and give the texture face.

**Solution.** The ray is (−0.66, −1). X times start at 0.75758 and increase by 1.51515. Y times start at 0.5 and increase by 1. The visited cells are (2, 1) at 0.5, (1, 1) at 0.75758 and (1, 0) at 1.5. The south face is visible at hit X = 1.51. Texture column floor(0.51 × 96) = 48. The center ray also has depth 1.5. Their Euclidean lengths differ.

### Lab C · Predict a collision

Face east at (3.84, 2.5) on compass.cub. Hold W and D for one 1/60-second update. Compute each attempted displacement before deciding which one is accepted.

**Solution.** Each component is 0.05 / √2 ≈ 0.03536. The proposed right edge is 3.84 + 0.03536 + 0.15 = 4.02536, inside the wall at x = 4. Reject X. The Y attempt uses the old X and succeeds. The result is approximately (3.84, 2.53536). The player slides south.

### Lab D · Explain a failure after three textures

```sh
sed 's|^EA .*|EA ./obj/absent-texture.xpm|' maps/demo.cub > obj/bad-ea.cub
./cub3D obj/bad-ea.cub
```

Run this with a working X display after building. The scene itself parses. MLX creates a window and frame, then loads NO, SO and WE. EA fails validation. Explain how cleanup skips the empty fourth slot, destroys three images and the frame, destroys the window, closes the display and releases the remaining CPU allocations. Without an X display the earlier initialization step fails instead.

### Lab E · Practice a live modification

In a practice copy, add a single `# define PLANE_SCALE 0.577350269` to cub3d.h and use it for both plane components in spawn and turn_player. Predict a narrower view. Turn through a full circle and confirm the field of view stays stable. The center ray remains unchanged because camera_x is zero there. Check the edges visually as well. A passing center test alone cannot prove the change worked.

## 15. Final review

### A ten-minute partner defense

| Minute | Speaker | Task |
|---|---|---|
| 0–2 | First partner | Start from main, describe initialization and reject an invalid map. |
| 2–4 | Second partner | Draw the player, plane and one off-center ray. Trace the first two crossings. |
| 4–6 | First partner | Identify the wall face, texture column, texture row and final byte address. |
| 6–8 | Second partner | Explain simultaneous movement, a blocked axis, focus loss and shutdown. |
| 8–10 | Both | Swap topics. Each partner predicts the result of one small code change before testing. |

### Ten facts to recall without notes

1. Grid access is row first, and Y increases downward.
2. The spawn becomes floor at the center of its tile.
3. Direction has length one. The perpendicular plane has length 0.66.
4. A ray equals forward plus the signed camera fraction times the plane.
5. DDA compares crossing times and saves the winning time before incrementing it.
6. The dot product with forward is one, so that time is forward depth.
7. The crossed axis and step sign choose the face. The other coordinate selects the texel.
8. Clip screen rows and keep the original projected height for sampling.
9. Scale motion by elapsed seconds, normalize diagonals and resolve axes separately.
10. Stop the loop before destroying its resources. Free owners once and leave borrowed addresses alone.

### Further reading in this repository

Read [the project instructions and references](../README.md), then open [the public structures](../includes/cub3d.h), [the X11 loop](../minilibx/mlx_loop.c), [the texture decoder](../minilibx/mlx_xpm.c) and [the actual regression tests](../tests/test_rays.c). For each function, identify the inputs, outputs, assumptions and ownership. Both partners should be able to explain any section and modify it without prompts.
