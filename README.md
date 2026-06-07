# Fancy Snake

A simple snake game made in C++ using [raylib](https://github.com/raysan5/raylib).
This is my first project with raylib. I made it as a learning and introduction exercise for raylib in C/C++. 

## Dependencies
- raylib (project dependency)
- cmake (build dependency)
- ninja (build dependency)


## Build and Run
1. Configure the project and generate the build files.

```bash
$ cmake -B build -G Ninja
```
2. Build the project. Example, with `ninja`.

```bash
$ ninja -C build
```
3. Run the game. 

```bash
$ ./build/fancysnake
```

## Game controls
1. Use arrow keys to change direction.
2. Use `r` to reset the game.
3. Use `p` to pause the game.

## Acknowledgement
1. Tutorial I followed - [C++ Snake game using raylib - Beginner Tutorial 🐍 (OOP)](https://youtu.be/LGqsnM_WEK4)
2. Sounds - [pixabay.com](pixabay.com)

Thanks for stopping by!
