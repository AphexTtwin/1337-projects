# cub3D

## 📖 Project Overview

cub3D is a 3D graphical project inspired by Wolfenstein 3D, the first-ever first-person shooter (FPS) game. You'll create a dynamic view inside a maze using raycasting techniques.

## 🎯 Objectives

- Learn raycasting algorithm
- Implement 3D graphics rendering from a 2D map
- Work with MinilibX graphics library
- Handle textures and sprites
- Manage keyboard and mouse events
- Understand mathematical concepts in graphics programming

## 🎮 Features

### Mandatory Part
- First-person view inside a maze
- Render different wall textures (North, South, East, West)
- Different colors for floor and ceiling
- Smooth window management
- Move through the maze (W, A, S, D)
- Rotate view (arrow keys or mouse)
- Parse map from `.cub` configuration file
- Proper error handling

### Bonus Part
- Wall collisions
- Minimap system
- Doors that open and close
- Animated sprites
- Mouse rotation

## 🗺️ Map Configuration File

### .cub File Format

```
NO ./textures/north_wall.xpm
SO ./textures/south_wall.xpm
WE ./textures/west_wall.xpm
EA ./textures/east_wall.xpm

F 220,100,0
C 225,30,0

        1111111111111111111111111
        1000000000110000000000001
        1011000001110000000000001
        1001000000000000000000001
111111111011000001110000000000001
100000000011000001110111111111111
11110111111111011100000010001
11110111111111011101010010001
11000000110101011100000010001
10000000000000001100000010001
10000000000000001101010010001
11000001110101011111011110N0111
11110111 1110101 101111010001
11111111 1111111 111111111111
```

### Map Elements
| Character | Meaning |
|-----------|---------|
| `0` | Empty space |
| `1` | Wall |
| `N` | Player starting position (facing North) |
| `S` | Player starting position (facing South) |
| `E` | Player starting position (facing East) |
| `W` | Player starting position (facing West) |
| ` ` | Void (outside map) |

### Configuration Elements
- `NO`: Path to north wall texture
- `SO`: Path to south wall texture  
- `WE`: Path to west wall texture
- `EA`: Path to east wall texture
- `F`: Floor color (RGB: 0-255)
- `C`: Ceiling color (RGB: 0-255)

## 🛠️ Compilation

```bash
make        # Compile cub3D
make clean  # Remove object files
make fclean # Remove object files and executable
make re     # Recompile everything
make bonus  # Compile with bonus features
```

## 📝 Usage Example

```bash
# Run the game
./cub3D maps/map.cub

# With different maps
./cub3D maps/simple.cub
./cub3D maps/complex.cub
./cub3D maps/huge.cub

# Error cases
./cub3D maps/invalid.cub
Error: Invalid map configuration

./cub3D
Error: Missing map file

./cub3D map1.cub map2.cub
Error: Too many arguments
```

## 🎮 Controls

### Movement
- `W`: Move forward
- `S`: Move backward
- `A`: Strafe left
- `D`: Strafe right

### View Rotation
- `←` (Left arrow): Rotate view left
- `→` (Right arrow): Rotate view right
- Mouse movement: Rotate view (bonus)

### Other
- `ESC`: Exit program
- `X` (close window button): Exit program

## 🔬 Raycasting Algorithm

### Core Concept
Raycasting creates a 3D perspective from a 2D map by:
1. Casting rays from player position
2. Finding where rays hit walls
3. Calculating wall distances
4. Drawing vertical wall slices based on distance

### Key Steps

#### 1. Ray Initialization
```c
// For each x column on screen
for (int x = 0; x < SCREEN_WIDTH; x++)
{
    // Calculate ray position and direction
    double camera_x = 2 * x / (double)SCREEN_WIDTH - 1;
    double ray_dir_x = dir_x + plane_x * camera_x;
    double ray_dir_y = dir_y + plane_y * camera_x;
}
```

#### 2. DDA Algorithm
Digital Differential Analysis to find wall hits:
```c
// Which box of the map we're in
int map_x = (int)pos_x;
int map_y = (int)pos_y;

// Length of ray from one side to next
double delta_dist_x = fabs(1 / ray_dir_x);
double delta_dist_y = fabs(1 / ray_dir_y);

// Calculate step and initial side_dist
```

#### 3. Wall Distance Calculation
```c
// Perpendicular distance (avoids fish-eye effect)
if (side == 0)
    perp_wall_dist = (map_x - pos_x + (1 - step_x) / 2) / ray_dir_x;
else
    perp_wall_dist = (map_y - pos_y + (1 - step_y) / 2) / ray_dir_y;
```

#### 4. Wall Height Calculation
```c
// Calculate height of line to draw
int line_height = (int)(SCREEN_HEIGHT / perp_wall_dist);

// Calculate lowest and highest pixel to fill
int draw_start = -line_height / 2 + SCREEN_HEIGHT / 2;
int draw_end = line_height / 2 + SCREEN_HEIGHT / 2;
```

#### 5. Texture Mapping
```c
// Calculate texture coordinate
double wall_x; // Where wall was hit
if (side == 0)
    wall_x = pos_y + perp_wall_dist * ray_dir_y;
else
    wall_x = pos_x + perp_wall_dist * ray_dir_x;
wall_x -= floor(wall_x);

// x coordinate on the texture
int tex_x = (int)(wall_x * texture_width);
```

## 🖼️ MinilibX Functions

### Window Management
```c
void *mlx_init();
void *mlx_new_window(void *mlx, int width, int height, char *title);
int mlx_destroy_window(void *mlx, void *win);
```

### Image Handling
```c
void *mlx_new_image(void *mlx, int width, int height);
char *mlx_get_data_addr(void *img, int *bpp, int *size_line, int *endian);
int mlx_put_image_to_window(void *mlx, void *win, void *img, int x, int y);
```

### Texture Loading
```c
void *mlx_xpm_file_to_image(void *mlx, char *filename, int *width, int *height);
```

### Events
```c
int mlx_hook(void *win, int event, int mask, int (*f)(), void *param);
int mlx_loop(void *mlx);
int mlx_loop_hook(void *mlx, int (*f)(), void *param);
```

### Key Events
- Key press: `2`
- Key release: `3`
- Close window: `17`

## 🧮 Mathematical Concepts

### Vector Operations
```c
// Player direction vector
double dir_x, dir_y;

// Camera plane vector (perpendicular to direction)
double plane_x, plane_y;

// Rotation
double old_dir_x = dir_x;
dir_x = dir_x * cos(rot_speed) - dir_y * sin(rot_speed);
dir_y = old_dir_x * sin(rot_speed) + dir_y * cos(rot_speed);
```

### Frame Rate Management
```c
// Calculate frame time for smooth movement
old_time = time;
time = get_time();
double frame_time = (time - old_time) / 1000.0;

// Movement speed
double move_speed = frame_time * 5.0;
double rot_speed = frame_time * 3.0;
```

## 🎨 Textures

### Texture Format
- Use `.xpm` files (X PixMap format)
- Size: typically 64x64 pixels
- Four textures needed: North, South, East, West

### Creating Textures
```c
// Load texture
void *img = mlx_xpm_file_to_image(mlx, path, &width, &height);
int *data = (int *)mlx_get_data_addr(img, &bpp, &size_line, &endian);

// Access pixel
int color = data[y * width + x];
```

## 🧪 Testing

### Map Validation
```bash
# Valid maps
./cub3D maps/valid_simple.cub
./cub3D maps/valid_complex.cub

# Invalid maps - should show errors
./cub3D maps/open_map.cub          # Map not closed by walls
./cub3D maps/invalid_char.cub      # Invalid character in map
./cub3D maps/no_player.cub         # No player position
./cub3D maps/multiple_players.cub  # Multiple player positions
./cub3D maps/missing_texture.cub   # Texture file doesn't exist
./cub3D maps/wrong_extension.cub   # Wrong file extension
```

### Performance Testing
- Large maps (100x100+)
- High resolution rendering
- Smooth movement and rotation
- No memory leaks (valgrind)

## ⚠️ Common Challenges

1. **Fish-eye Effect**: Walls appear curved
   - Solution: Use perpendicular distance, not Euclidean

2. **Texture Stretching**: Textures don't align properly
   - Solution: Correct texture coordinate calculation

3. **Memory Leaks**: Many image allocations
   - Solution: Track and free all MLX objects

4. **Performance**: Slow rendering
   - Solution: Optimize raycasting loop, use frame time

5. **Map Parsing**: Complex parsing logic
   - Solution: Robust parser with good error handling

## 💡 Optimization Tips

1. **Use Image Buffer**: Draw to image, then put to window once
2. **Minimize MLX Calls**: Batch operations when possible
3. **Integer Math**: Use int instead of float where possible
4. **Cache Textures**: Load once, reuse
5. **Frame Limiting**: Cap frame rate if needed

## ✅ Key Learnings

- Raycasting algorithm
- 3D graphics from 2D data
- Texture mapping
- Event handling
- Graphics library usage (MinilibX)
- Vector mathematics
- Performance optimization
- Game loop implementation

## 🎓 Skills

`C` `Graphics Programming` `Raycasting` `MinilibX` `Mathematics` `Game Development` `Event Handling`

## 📂 Project Files

```
cub3D/
├── src/
│   ├── main.c              # Entry point
│   ├── parser.c            # Parse .cub file
│   ├── raycasting.c        # Raycasting algorithm
│   ├── render.c            # Rendering logic
│   ├── textures.c          # Texture handling
│   ├── movement.c          # Player movement
│   ├── events.c            # Event handling
│   └── utils.c             # Helper functions
├── include/
│   └── cub3d.h             # Header file
├── maps/
│   ├── map.cub             # Example map
│   └── test_maps/          # Test maps
├── textures/
│   ├── north.xpm
│   ├── south.xpm
│   ├── east.xpm
│   └── west.xpm
└── Makefile
```

## 🏁 Success Criteria

- Correct raycasting implementation
- All textures displayed correctly
- Smooth movement and rotation
- Proper map parsing and validation
- Clean window management
- No memory leaks
- Error handling for all cases
- 60 FPS or smooth animation
- Follows norminette standards

## 📚 Useful Resources

- Lode's Raycasting Tutorial: https://lodev.org/cgtutor/raycasting.html
- Wolfenstein 3D source code
- MinilibX documentation
- Trigonometry basics

---

**Note**: This project is your first dive into graphics programming. It's challenging but incredibly rewarding when you see your 3D maze come to life!
