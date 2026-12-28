*This project has been created as part of the 42 curriculum by osouadi, ebabkran

# cub3D

## Description

cub3D is a first-person maze exploration project written in C using MiniLibX.
Inspired by Wolfenstein 3D, it uses raycasting to create a real-time 3D-like
view of a two-dimensional map.

The goal is to explore computer graphics, mathematical algorithms, event
handling, map parsing and memory management through the development of a
simple rendering engine.

## Features

The mandatory project includes:

- First-person rendering using raycasting.
- Different wall textures for the north, south, east and west directions.
- Configurable floor and ceiling colors.
- Player movement and camera rotation using the keyboard.
- Parsing and validation of `.cub` scene files.
- Error reporting for invalid scene configurations.
- Clean exit using the Escape key or the window close button.

## Instructions

### Prerequisites

- A C compiler (`cc`).
- Make.
- MiniLibX and the system libraries required by your MiniLibX version.
- The C math library (`libm`).

### Compilation

From the root of the repository, run:

```bash
make
```

### Execution

Run the executable with a valid `.cub` scene file:

```bash
./cub3D path/to/map.cub
```

Replace `path/to/map.cub` with the path to an existing map in the repository.

### Controls

| Key | Action |
| --- | --- |
| W | Move forward |
| S | Move backward |
| A | Move left |
| D | Move right |
| Left arrow | Rotate left |
| Right arrow | Rotate right |
| ESC | Exit the program |

### Makefile commands

| Command | Description |
| --- | --- |
| `make` or `make all` | Compile the project |
| `make clean` | Remove object files |
| `make fclean` | Remove object files and the executable |
| `make re` | Rebuild the project |

## Map Format

The `.cub` file defines the wall textures, floor and ceiling colors, and maze layout.

Example:

```text
NO ./textures/north.xpm
SO ./textures/south.xpm
WE ./textures/west.xpm
EA ./textures/east.xpm

F 100,100,100
C 135,206,235

111111
100001
10N001
100001
111111
```

The texture paths above are examples and must point to existing texture files.

| Identifier | Meaning |
| --- | --- |
| `NO`, `SO`, `WE`, `EA` | Direction-specific wall texture paths |
| `F`, `C` | Floor and ceiling RGB colors (0–255 per channel) |
| `0` | Empty space |
| `1` | Wall |
| `N`, `S`, `E`, `W` | Player starting position and orientation |

The map must appear last in the file and be surrounded by walls. Spaces in
the map layout must be handled correctly. Invalid configurations must produce
an explicit error message.

## How Raycasting Works

Raycasting creates a 3D-like perspective from a 2D map by projecting rays
from the player's position across the field of view.

1. A ray is cast for each vertical screen column.
2. The intersection between the ray and a wall is calculated.
3. The wall distance determines the height of the projected wall slice.
4. The appropriate wall texture is sampled and rendered.

Nearby walls appear larger, while distant walls appear smaller, creating
the illusion of depth.

## Technologies

- C
- MiniLibX
- Makefile
- Raycasting
- Computer graphics
- Mathematical algorithms

## Resources

- [Lode's Computer Graphics Tutorial – Raycasting](https://lodev.org/cgtutor/raycasting.html)

- cub3D project subject.
