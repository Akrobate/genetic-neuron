# Genetic neuron

Experimental project of implementation of genetic learning algorithm.

Implemented in C++.

Creatures learn to eat by evolving a small neural network.

Each creature has a perceptron with no hidden layer: 6 sensor inputs plus 1 bias input always set to 1, 2 continuous outputs, integer weights from -128 to 127. A frontal sensor looks at the nearest food in the half-circle ahead and turns on one of the 6 bits, according to the angle. If nothing is visible, all 6 sensor bits stay 0. The network sums the weights of the active inputs, including the bias weight, then maps each sum through an activation function chosen in `main.cpp`. `ACTIVATION_SIGMOID` gives a motor speed between 0 and 7. `ACTIVATION_TANH` gives a motor speed between -7 and 7, so a motor can reverse. `ACTIVATION_HARD_TANH` is linear until it saturates at -7 or 7. `ACTIVATION_RELU` stays at 0 for a negative sum, then rises linearly up to 7. Output 0 is the right motor, output 1 is the left motor. The faster motor turns, the slower one moves forward.

The world is 1000×1000. On startup, if no `data/test2-<n>.txt` file exists, the program creates 20 creatures with random weights and 100 food items. Touching an item removes it and increments `eaten`. Items reappear to keep the count. Change `activationFunction` in `main.cpp` to switch between sigmoid, tanh, hard tanh, and ReLU.

Every simulated minute (6000 steps, one real minute at x1) the generation is saved to `data/test2-<n>.txt`, then replaced:

- the hungriest half is kept as-is;
- the other half are children: parents are picked by roulette (`eaten + 1`), their brains (integer weights, including the 2 bias weights) are crossed at 2 or 3 points, and one weight is shifted by a small random amount with a 1 in 10 chance.

The OpenGL window only displays this, and it can be resized. Right arrow speeds the simulation up (x1, x2, x5, x10, x100), left arrow slows it down. Up arrow changes the camera, P pauses, Escape quits. G toggles a graph of each generation's total score over the simulation. `moove()` calls only the network.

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
g++ -o bin/brain-tests tests/brain.cpp src/PerceptronBrain.cpp && ./bin/brain-tests
```
