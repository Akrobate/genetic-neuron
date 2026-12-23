# Genetic neuron

Experimental project of implementation of genetic learning algorithm.

Implemented in C++.

Creatures learn to eat by evolving a small neural network.

Each creature has a perceptron with no hidden layer: 6 sensor inputs plus 1 bias input always set to 1, 14 outputs, integer weights from -128 to 127. A frontal sensor looks at the nearest food in the half-circle ahead and turns on one of the 6 bits, according to the angle. If nothing is visible, all 6 sensor bits stay 0. The network sums the weights of the active inputs, including the bias weight; an output is 1 when the sum is positive. Those 14 bits are two motors: each motor speed is the number of its 7 bits that are on (0 to 7). The faster motor turns, the slower one moves forward. If both are 0, the creature stays still.

The world is 1000×1000. On startup, if no `data/test2-<n>.txt` file exists, the program creates 20 creatures with random weights and 100 food items. Touching an item removes it and increments `eaten`. Items reappear to keep the count.

Every simulated minute (6000 steps, one real minute at x1) the generation is saved to `data/test2-<n>.txt`, then replaced:

- the hungriest half is kept as-is;
- the other half are children: parents are picked by roulette (`eaten + 1`), their brains (bit strings, 8 bits per weight, including the 14 bias weights) are crossed at 2 or 3 points, and one bit is flipped with a 1 in 10 chance.

The OpenGL window only displays this. Right arrow speeds the simulation up (x1, x2, x5, x10, x100), left arrow slows it down. Up arrow changes the camera, P pauses, Escape quits. G toggles a graph of each generation's total score over the simulation. `moove()` calls only the network.

The sensor is updated after the move, so the network reacts to the previous frame.

## Build on Linux

Dependencies (Ubuntu / Debian):

```bash
sudo apt install g++ libsdl1.2-dev libglu1-mesa-dev libsdl-ttf2.0-dev
```

From the project root:

```bash
mkdir -p bin
g++ -std=c++20 -o bin/genetic-neuron main.cpp src/*.cpp $(sdl-config --cflags --libs) -lSDL_ttf -lGL -lGLU
```

Run (a graphical session is required; SDL opens a window):

```bash
./bin/genetic-neuron
```

Unit tests (brain export and import, no window):

```bash
g++ -o bin/brain-tests tests/brain.cpp src/PerceptronBrain.cpp src/BinaryConverter.cpp && ./bin/brain-tests
```
