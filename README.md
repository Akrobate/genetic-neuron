# Genetic neuron

Experimental project of implementation of genetic learning algorithm.

Implemented in C++

## Build on Linux

Dependencies (Ubuntu / Debian):

```bash
sudo apt install g++ libsdl1.2-dev libglu1-mesa-dev
```

From the project root:

```bash
mkdir -p bin
g++ -o bin/genetic-neuron main.cpp src/*.cpp $(sdl-config --cflags --libs) -lGL -lGLU
```

Run (a graphical session is required; SDL opens a window):

```bash
./bin/genetic-neuron
```
