#pragma once

#include <cstdlib>
#include <math.h>
#include <vector>

using namespace std;

class BinaryConverter
{
    public:
        int toDecimalConvert(vector<bool> bin);
        vector<bool> toBinaryConvert(int unsigned decimalInt);
        vector<bool> normalizeBinary(vector<bool> vect, int sizeNeeded);
    protected:
    private:
};
