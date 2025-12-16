#include <iostream>
#include <vector>
#include <string>

using namespace std;


void processVector(const vector<int>& vector);
vector<int> permutate(const vector<int>& input, const vector<int>& permutation);
vector<int> getInversePermutation(const vector<int>& permutation);
vector<int> text_to_binari(const char& texto);
string binari_to_text(const vector<int>& bits);


class GeneratorKey {
public:
    GeneratorKey(const vector<int>& key);
    vector<int> skey1;
    vector<int> skey2;

private:
    vector<int> key;
    vector<int> p10;
    vector<int> p8;

    vector<int> shiftLeft(const vector<int>& input, int rotate);
    void generateKey();
};


class SDES {
public:
    SDES();
    vector<int> encrypt(const vector<int>& input, const vector<int>& skey1, const vector<int>& skey2);

private:
    struct FxResult {
        vector<int> left;
        vector<int> right;
    };

    vector<int> IP;
    vector<int> EP;
    vector<vector<vector<int>>> s0;
    vector<vector<vector<int>>> s1;

    vector<int> xorOperation(const vector<int>& i1, const vector<int>& i2);
    pair<vector<int>, vector<int>> getLeftRight(const vector<int>& input);
    vector<int> sMap(const vector<int>& input, const vector<vector<vector<int>>>& _smap);
    FxResult fx(const vector<int>& input, const vector<int>& key);
    vector<int> switchBits(const vector<int>& left, const vector<int>& right);
    vector<int> join(const vector<int>& left, const vector<int>& right);
};


