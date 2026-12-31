#include <cassert>
#include <cstdlib>

#include "../include/PerceptronBrain.h"

using namespace std;

static void expectSame(const vector<int>& a, const vector<int>& b) {
    assert(a.size() == b.size());
    for (size_t i = 0; i < a.size(); i++)
        assert(a[i] == b[i]);
}

int main() {
    srand(1);
    PerceptronBrain brain;
    brain.initRandomPoids();

    vector<int> poids = brain.exportVectorPoids();
    assert(brain.in.size() == 7);
    assert(brain.in[6] == true);
    assert(brain.out.size() == 2);
    assert(poids.size() == 14);

    PerceptronBrain wide(8);
    assert(wide.in.size() == 9);
    assert(wide.in[8] == true);
    assert(wide.exportVectorPoids().size() == 18);

    PerceptronBrain finer(12);
    assert(finer.in.size() == 13);
    assert(finer.in[12] == true);
    assert(finer.exportVectorPoids().size() == 26);

    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 7; j++) {
            brain.poids[i][j] = 0;
        }
        brain.poids[i][6] = 10;
    }
    brain.think();
    for (int i = 0; i < 2; i++) {
        assert(brain.out[i] > 3.5);
        assert(brain.out[i] < 7.0);
    }

    for (int i = 0; i < 2; i++)
        brain.poids[i][6] = -10;
    brain.think();
    for (int i = 0; i < 2; i++) {
        assert(brain.out[i] > 0.0);
        assert(brain.out[i] < 3.5);
    }

    brain.in[0] = 1;
    brain.poids[0][0] = 80;
    brain.think();
    assert(brain.out[0] > brain.out[1]);

    brain.importVectorPoids(poids);
    expectSame(poids, brain.exportVectorPoids());

    vector<int> tooShort(3, 0);
    brain.importVectorPoids(tooShort);
    expectSame(poids, brain.exportVectorPoids());

    PerceptronBrain::setActivation(ACTIVATION_TANH);
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 7; j++) {
            brain.poids[i][j] = 0;
        }
    }
    for (int j = 0; j < 6; j++) {
        brain.in[j] = 0;
    }
    brain.poids[0][6] = 10;
    brain.poids[1][6] = -10;
    brain.think();
    assert(brain.out[0] > 0.0);
    assert(brain.out[0] < 7.0);
    assert(brain.out[1] < 0.0);
    assert(brain.out[1] > -7.0);

    PerceptronBrain::setActivation(ACTIVATION_HARD_TANH);
    brain.poids[0][6] = 10;
    brain.poids[1][6] = -10;
    brain.think();
    assert(brain.out[0] > 0.0);
    assert(brain.out[0] < 7.0);
    assert(brain.out[1] < 0.0);
    assert(brain.out[1] > -7.0);

    brain.poids[0][6] = 127;
    brain.poids[1][6] = -127;
    brain.think();
    assert(brain.out[0] == 7.0);
    assert(brain.out[1] == -7.0);

    PerceptronBrain::setActivation(ACTIVATION_RELU);
    brain.poids[0][6] = 10;
    brain.poids[1][6] = -10;
    brain.think();
    assert(brain.out[0] > 0.0);
    assert(brain.out[0] < 7.0);
    assert(brain.out[1] == 0.0);

    brain.poids[0][6] = 127;
    brain.think();
    assert(brain.out[0] == 7.0);

    PerceptronBrain::setActivation(ACTIVATION_SIGMOID);

    return 0;
}
