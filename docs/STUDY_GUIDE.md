# cub3D • From a map file to one frame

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
| t_game | MLX context, window, frame, textures, config, map, player, room effects, keys, timing and temporary lines | Local variable in main, passed by pointer while the event loop runs |
| t_config | Four owned texture path strings and two packed RGB values | Paths released during cleanup |
| t_map | Owned, null-terminated row array, width and height | After parsing until shutdown |
| t_player | Floating-point position, forward direction and camera plane | Updated by movement and turning |
| t_ray | Two direction components, integer cell, crossing times, increments, step signs, side and depth | Reused for each screen column |
| t_img | MLX image handle, borrowed pixel address, dimensions, bits per pixel, stride and endian flag | Destroy the MLX image once |
| t_rooms | Theme number, encounter count, walking distance left and timer | Zeroed for ordinary maps |
| t_scan | World-space row coordinates, increments and light | One textured surface scanline |
| t_effect | Face variant, size, horizontal offset and vertical bob | One animation frame |

In C, `game.player` reads a member of a structure. `game->player` means `(*game).player` when game is a pointer. Passing `&game` lets callbacks update the original object. It stays valid while main waits inside mlx_loop. A copy such as `old = game->player` saves the previous six numbers for measuring actual displacement.

```text
main
  ft_bzero → argument check → load_scene
  init_graphics → init_rooms → render_frame
  setup_hooks → mlx_expose_hook → present_frame → mlx_loop
    key_press → update_frame → turn_player / move_player
              → advance_rooms → render_frame → display image
    expose → present_frame
    Escape or close → close_game → mlx_loop_end
  free_game → return 0
```

Zero initialization makes every unallocated pointer NULL. An error anywhere in loading can therefore use the same cleanup code. The color fields later become −1 because zero is a valid color. MLX setup comes after scene validation, so most invalid inputs fail without opening a window.

### Build path

The [Makefile](../Makefile) transforms each relative C name in SRC into an object under obj/. The pattern rule creates the parent directory, includes the headers and compiles with -Wall -Wextra -Werror. Linking combines project objects, libft, MLX, Xext, X11 and libm. A header change rebuilds the project objects. The library rules build missing archives. If you change library sources directly, explicitly rebuild the library or run make re. The default build has one executable and no separate bonus target.

## 2. Parsing and validation

### From bytes to lines

1. [check_extension](../src/parsing/check_file.c) examines the basename after the final slash. A bare .cub is too short. The suffix must match exactly.
2. [read_file](../src/parsing/read_file.c) opens the file, calls read_all and closes its descriptor before checking the returned buffer. read_all reads up to BUF_SIZE bytes, terminates each chunk and joins it to the accumulated text. It frees the previous text after each join. Repeated joins can copy a large file many times.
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

### Ordinary maps

[render_frame](../src/render/render.c) paints the background and repeats init_ray, perform_dda and the selected wall routine once per column. A ray escaping the grid is treated as an error. [fill_frame and put_pixel](../src/render/image.c) work on CPU-accessible memory. Only the finished frame is presented to X11.

For a wall of unit height, the starting projection model is H / depth. draw_wall uses the whole screen when depth ≤ 1 and otherwise truncates the quotient, with a minimum of one pixel. Start at (H − height) / 2 and stop before start + height. That upper bound is exclusive. The rectangle from row 256 through 511 has 256 rows.

| Depth | Geometric height | Visible interval at H = 768 |
|---:|---:|---|
| 0.75 | 1024 | [0, 768) after clipping |
| 1 | 768 | [0, 768) |
| 3 | 256 | [256, 512) |
| 8.5 | 90.35 | [339, 429) for the demo center |

Clipping protects the screen edges. Collision protects player movement. A wall can fill the screen while the player is still outside it.

wall_color uses the crossed axis and step sign. The outward face is opposite the ray's travel along that axis.

| side | step | Visible wall face | Debug RGB |
|---|---|---|---|
| 0 | X positive | West | C96343 |
| 0 | X negative | East | F0AB66 |
| 1 | Y positive | North | 427487 |
| 1 | Y negative | South | 65A9AB |

### Memory layout

MLX creates the image. mlx_get_data_addr supplies the address, bits per pixel, bytes between row starts and byte order. For the supported 32-bit format, the byte offset is `y * line_len + x * 4`. With stride 4096, pixel (3, 2) begins at byte 8204. Padding may change the stride. The code accepts 32-bit buffers and assumes a compatible native packed pixel ordering. It does not implement pixel conversion for other layouts.

### Wallpaper sampling

[interior.c](../src/rooms/interior.c) recognizes exactly backrooms.cub, washrooms.cub and archive.cub by basename. init_rooms loads the NO path into textures[0] and stores its dimensions and pixel address. A missing wallpaper aborts initialization. Renaming a themed map changes the rendering mode.

1. wall_column computes the position along the hit face. For a vertical face, use pos_y + depth × ray_dir_y. For a horizontal face use pos_x + depth × ray_dir_x.
2. Subtract floor(hit) to obtain the fraction inside the tile. In our earlier trace, hit Y is 2.5. Its fraction 0.5 selects column 64 in a 128-wide image.
3. room_wall keeps the original floating-point height h, even if it exceeds the window. It clips only the visible row iteration. sample maps the center of each screen pixel to a texture row with `((y + 0.5 − H/2) / h + 0.5) × textureHeight` and clamps the index.
4. At depth 0.75, h is 1024 and the original wall starts at −128. The visible top row samples about one eighth of the way down the texture. Restarting at texture row zero would stretch the visible portion.
5. The code uses the texture's own stride when reading. A distance factor dims far walls. Side 1 is slightly darker to make changes of direction visible.

**Evaluation boundary.** All four identifiers are parsed, but ordinary scenes still use debug colors and themed scenes read only textures[0]. Test this by supplying four different labeled XPMs. Correct general support would require loading each image, choosing it with the face table, using that image's dimensions, testing asymmetrical artwork for horizontal reversals and handling failure at each load. A successful demo does not prove this requirement.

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

In [move.c](../src/events/move.c), update_frame first checks the key array and active effect timer. With no held keys and no effect it clears last_frame and removes the loop callback. MLX continues waiting for events. This avoids rendering a stationary view continuously. While keys are held, frame_time returns zero until roughly 1/60 second has elapsed. This limits drawing frequency without sleeping the loop.

gettimeofday supplies seconds and microseconds. Divide microseconds by 1,000,000.0. The first active frame and a backward clock jump use 1/60 second. A long pause is capped at 0.05 seconds. At 3 tiles per second the largest movement step is 0.15 tile. At 2 radians per second the largest turn is 0.1 radians.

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

## 7. How the room effects work

[Surface projection](../src/rooms/surfaces.c) uses one loop over half the screen. At distance y + 0.5 pixels from the horizon, the row depth is (H/2)/(y + 0.5). The half-pixel offset prevents division by zero. A row near the horizon corresponds to a larger world distance. The left edge samples position + d × (direction − plane). The right edge would add twice the plane, so each pixel adds 128 × d × plane / W after scaling world coordinates by 64.

- draw_scan writes mirrored floor and ceiling rows. Integer coordinate bits give repeated tile edges. XOR and a mask create deterministic carpet grain. The washrooms use darker seams.
- ceiling uses the low 6 bits for local 64-unit tile coordinates and 7 bits for a larger repeating light pattern. shade multiplies red and blue together with a channel mask, then green separately, shifting right by eight to divide by 256.
- [advance_rooms](../src/rooms/encounter.c) measures the Euclidean displacement after collision checks. Initial thresholds are 5, 6 and 7 tiles respectively. Turning or pushing directly into a wall adds no distance. The timer lasts 0.88 seconds of capped simulation time. While it is positive, motion does not count toward the next trigger.
- After a trigger, the count and level determine the next threshold between 10 and 22 tiles. This is deterministic. Releasing all keys still lets the animation finish. The last redraw restores the normal scene.
- draw_encounter calculates size, offset, bob and variant once per frame. draw_row transforms screen positions into local face coordinates, asks [mask.c](../src/rooms/mask.c) for a color and darkens the original pixel if mask returns −1. Squared distances form the eyes, two curves bound the grin and a repeating fractional coordinate shapes teeth. This is a screen overlay without a persistent enemy or wall occlusion.

## 8. Ownership and error handling

Read [free.c](../src/cleanup/free.c) alongside [main.c](../src/main.c). For each pointer, identify who allocated it, what references it and which function ends its lifetime.

| Resource | Created by | Released by |
|---|---|---|
| Scene file descriptor | open in read_file | close after read_all, including a read failure |
| Temporary file buffer | ft_strdup / ft_strjoin | read_all frees replaced buffers, read_file frees the final one |
| Raw lines and individual strings | split_lines and ft_substr | free_split on success, partial failure or free_game |
| Texture path strings | ft_strtrim | free_game loops over four slots |
| Grid and independent padded rows | build_grid and copy_row | free_split in free_game |
| MLX texture and frame handles | mlx_xpm_file_to_image and mlx_new_image | mlx_destroy_image in free_graphics |
| Pixel addresses | Borrowed from an image handle | Released with the image, never separately freed by game code |
| Window | mlx_new_window | mlx_destroy_window |
| X11 display and MLX context | mlx_init | mlx_destroy_display followed by free of this X11 context |
| Headless test frame | ft_calloc in test_rays.c | Explicit free by the test because it has no MLX owner |

**Normal exit.** close_game unregisters the frame hook and requests mlx_loop_end. The callback returns while the display and window still exist. After mlx_loop returns to main, free_game destroys graphics, releases the four path strings and frees the grid and raw lines. Released owner pointers are cleared. The bundled loop can reach its last synchronization and hook check even during shutdown.

**Failure example.** If a second player is found in the third row, copy_row has already attached the row to the zero-initialized grid. error_exit writes Error and an explanation to stderr, calls free_game and exits with status 1. Unallocated row slots remain NULL. No graphics were created. If wallpaper loading fails later, the same path also releases the existing frame, window and display.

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

A second make should avoid relinking. [test_rays.c](../tests/test_rays.c) traces 1,024 columns per scene, asserts a positive finite depth and a wall at every hit, prints the center ray and renders into a heap buffer. It does not load room textures, simulate a key press or test an X11 display.

| Scene | Center X | Center Y | Depth |
|---|---:|---:|---:|
| demo | 11 | 4 | 8.50 |
| backrooms | 19 | 10 | 16.50 |
| archive | 17 | 10 | 14.50 |
| washrooms | 15 | 11 | 12.50 |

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
| Keep basename backrooms.cub but give NO a missing file | Error after graphics initialization |
| Change only EA to a missing path | Current limitation exposed, it is not loaded |
| Hold W and an arrow, release, switch applications and return | Smooth combined movement, no stuck key |
| Stand close to a wall and turn by a full circle | No out-of-bounds access or widening view |
| Walk through the first themed trigger and release | Effect clears and idle view returns |
| Escape and window close on separate launches | Both return normally and release graphics |

For Linux, repeat both exit paths and at least one parsing and one graphics failure with Valgrind. On macOS use Apple leaks. Inspect the stack of any reported loss before assigning it to application or library code.

```sh
valgrind --leak-check=full --show-leak-kinds=all --track-fds=yes ./cub3D maps/demo.cub
leaks --atExit -- ./cub3D maps/backrooms.cub
```

### Symptom to source

| Symptom | Inspect first |
|---|---|
| Left half of screen repeats one direction | Floating-point division in init_ray |
| Map appears transposed | grid[y][x] and the spawn indices |
| Straight wall curves | Normalization of the ray or use of Euclidean length |
| Wall grows behind you | Step signs and saving depth before the increment |
| Image has diagonal streaks | Byte stride, bpp and row address |
| Wallpaper stretches near the camera | Original projected height in sample |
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
| 31 | Which textures are actually displayed? | Ordinary maps show solid face colors. Themed maps sample the NO texture on all walls. |
| 32 | How do press and release support simultaneous actions? | Each key updates its own flag. update_frame reads all flags together. |
| 33 | Why clear keys on focus loss? | A release may be delivered to another application. Clearing prevents continued motion. |
| 34 | Why use delta time? | It scales distance and angle by elapsed time. The cap prevents a large jump after a pause. |
| 35 | Why divide diagonal movement by √2? | Two perpendicular unit inputs have combined length √2. Normalization keeps speed consistent. |
| 36 | Why update X and Y separately? | A blocked component can be rejected while allowing motion parallel to the wall. |
| 37 | How does the effect know the player walked? | It subtracts actual displacement from a remaining distance, after collision checks. |
| 38 | Why does Escape defer cleanup? | MLX may still access its context after dispatch. Ending the loop first leaves it valid until control returns. |
| 39 | What is the difference between a leak and an invalid read? | A leak loses ownership of allocated memory. An invalid read accesses memory outside its valid lifetime or bounds. One test cannot rule out both. |
| 40 | What does make test leave unverified? | X11 callbacks, texture loading, live movement and themed rendering require separate interactive or integration tests. |

## 11. Live modification practice

| Requested change | Edit | Verify |
|---|---|---|
| Narrow the field of view | Replace 0.66 consistently in spawn and turn_player, preferably with one header constant | Turn once and check the view stays narrow |
| Slow the player by half | Change MOVE_SPEED from 3.0 to 1.5 | Hold W for the same interval and compare distance |
| Invert arrow rotation | Reverse the subtraction forming turn | Right now turns counterclockwise and movement follows the new view |
| Recolor just west-facing walls | Change the side 0, positive X return in wall_color | Test in demo.cub facing east |
| Disable scares but keep textured rooms | Skip advance_rooms from a fresh process while retaining room rendering | Walk through the first trigger and verify ordinary motion |
| Explain a fourth texture load failure | Sketch a four-slot loader assigning each handle to the game as it succeeds | The existing free_graphics loop destroys previously loaded images and ignores NULL slots |

### Final rehearsal

1. One partner draws the camera and walks through the demo center hit with no laptop. The other verifies the result with make test.
2. Swap roles. Trace failures before parsing, halfway through a grid and during wallpaper initialization. Name every owner still alive at each point.
3. Build from tracked files in a clean checkout, verify that both new room source files and all XPMs are present, then demonstrate a close and a failed launch.
4. Explain outstanding requirements honestly. General directional texture support and a separate bonus build remain open. The themed overlay is an extra and does not establish sprite bonus credit.

For the actual submission checklist, use the current campus subject and evaluation sheet. These practice questions are derived from this codebase.
