#include <cassert>
#include <cstdlib>
#include <string>

#include "../include/PerceptronBrain.h"
#include "../include/BinaryConverter.h"

using namespace std;

static void expectSame(const vector<int>& a, const vector<int>& b) {
    assert(a.size() == b.size());
    for (size_t i = 0; i < a.size(); i++)
        assert(a[i] == b[i]);
}

static void expectBits(PerceptronBrain& brain, int weight, const char* bits) {
    vector<int> value(1, weight);
    assert(brain.exportStringVector(value, 8) == bits);
    vector<int> back = brain.importStringVector(bits, 8);
    assert(back.size() == 1);
    assert(back[0] == weight);
}

int main() {
    srand(1);
    PerceptronBrain brain;
    brain.initRandomPoids();

    vector<int> poids = brain.exportVectorPoids();
    assert(poids.size() == 84);

    PerceptronBrain wide(8);
    assert(wide.exportVectorPoids().size() == 112);

    brain.initRandomPoids();
    brain.importVectorPoids(poids);
    expectSame(poids, brain.exportVectorPoids());

    string encoded = brain.exportStringVector(poids, 8);
    assert(encoded.size() == poids.size() * 8);

    brain.initRandomPoids();
    vector<int> decoded = brain.importStringVector(encoded, 8);
    expectSame(poids, decoded);
    brain.importVectorPoids(decoded);
    expectSame(poids, brain.exportVectorPoids());
    assert(brain.exportStringBrain(8) == encoded);

    expectBits(brain, -128, "00000000");
    expectBits(brain, 0, "10000000");
    expectBits(brain, 127, "11111111");

    BinaryConverter bin;
    vector<bool> raw = bin.toBinaryConvert(255);
    assert(raw.size() == 8);
    vector<bool> padded = bin.normalizeBinary(raw, 10);
    assert(padded.size() == 10);
    assert(padded[0] == false && padded[1] == false);
    assert(bin.toDecimalConvert(padded) == 255);

    return 0;
}
