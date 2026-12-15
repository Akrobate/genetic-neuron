#include "../include/BinaryConverter.h"

int BinaryConverter::toDecimalConvert(vector<bool> bin) {
    int decimalInt = 0;
    for (int i = 0; i < bin.size(); i++) {
        if (bin[i]) {
            decimalInt = decimalInt * 2 + 1;
        } else {
            decimalInt = decimalInt * 2;
        }
    }
    return decimalInt;
}


vector<bool> BinaryConverter::normalizeBinary(vector<bool> vect, int sizeNeeded) {

    vector<bool> result;
    int vectSize = vect.size();
    int _difSize = 0;

    if (sizeNeeded < vectSize) {    // gestion du cas d'erreur
        exit(0);
    }

    _difSize = sizeNeeded - vectSize;

    int x = 0;
    for (int i = 0; i < sizeNeeded; i++) {
        if (i < _difSize) {
            result.push_back(false);
        } else {
            result.push_back(vect[x]);
            x++;
        }
    }

    return result;

}


vector<bool> BinaryConverter::toBinaryConvert(int unsigned decimalInt) {

        int unsigned valeur; // decimalInt
        vector<bool> result;
        vector<bool> reversedBin;

        int x=0;
        int i;
        int reste=0;
        int binaire=0;


        valeur = decimalInt;

        while (valeur > 0) {
            reste = valeur%2 ;//calcul le reste

            if (reste==1) {
                result.push_back(true);
            } else {
                result.push_back(false);
            }

            x++;
            valeur = valeur/2;
        }

        for (int i = (result.size() - 1); i >= 0; i--) {
            reversedBin.push_back(result[i]);
        }

        return reversedBin;


}
