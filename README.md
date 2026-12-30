# cub3D

A first-person maze written in C. It uses raycasting to turn a 2D map into a textured 3D view, in the style of Wolfenstein 3D.

Built by a team of two for the 42 curriculum at 1337 Khouribga.

I also made a [browser version](https://osouadi.vercel.app/#projects) that you can play without installing anything.

![cub3D showing textured walls, a door and the minimap](docs/screenshot.png)

## Features

- Textured walls, with a different texture for each direction
- Doors that open and close
- Minimap with zoom, and a full-screen map
- Keyboard movement, sprinting and mouse look
- Wall collisions and an animated sprite
- Validation of `.cub` map files, with error messages

## Tech stack

C, MiniLibX, Make

## Install and run

**The Makefile and key codes are for macOS.** You need a C compiler, Make, and MiniLibX for macOS (OpenGL version) installed where the compiler can find `mlx.h` and `libmlx`.

```bash
git clone https://github.com/osouadi/Cub-3D.git
cd Cub-3D
make
./cub3D maps/m1.cub
```

`maps/` contains two other maps, `m2.cub` and `m3.cub`.

## Controls

| Key | Action |
| --- | --- |
| `W` `A` `S` `D` | Move |
| Left / right arrows, mouse | Look around |
| `Shift` | Sprint |
| `O` | Open or close a door |
| `Space` | Play the sprite animation |
| Up / down arrows | Zoom the minimap |
| `M` | Show or hide the full map |
| `Esc` | Quit |

## Map format

```text
NO ./textures/wall_side-1.xpm
SO ./textures/wall_side-2.xpm
WE ./textures/wall_side-3.xpm
EA ./textures/wall_side-4.xpm
F 51,51,51
C 173,216,230

1111111
1000001
10N0D01
1000101
1111111
```

`NO`, `SO`, `WE` and `EA` are wall textures. `F` and `C` are the floor and ceiling colors. In the map, `1` is a wall, `0` is open space, `D` is a door, and `N`, `S`, `E` or `W` is the player's start and direction. The map comes last and must be closed by walls.

## Team

- [osouadi](https://github.com/osouadi) (me): raycasting, wall rendering, movement, mouse look and doors
- ebabkran: map parsing and validation, minimap and helper functions

## What I learned

- How to find where a ray meets a wall, and turn that distance into a wall height
- How to map a texture onto each column of the screen
- How to keep keyboard and mouse input in step with a render loop

## Resources

- [Lode's raycasting tutorial](https://lodev.org/cgtutor/raycasting.html)
