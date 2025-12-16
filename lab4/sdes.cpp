#include "SDES.h"

void processVector(const vector<int>& vector) {
    for (int i : vector) {
        std::cout << i;
    }
    std::cout << " ";
}

vector<int> permutate(const vector<int>& input, const vector<int>& permutation) {
    vector<int> _permutation;
    for (const auto& element : permutation) {
        _permutation.push_back(input[element]);
    }
    return _permutation;
}

vector<int> getInversePermutation(const vector<int>& permutation) {
    vector<int> inversePermutation(permutation.size());
    for (size_t i = 0; i < permutation.size(); ++i) {
        inversePermutation[permutation[i]] = i;
    }
    return inversePermutation;
}

vector<int> text_to_binari(const char& texto) {
    vector<int> bits;
    for (int i = 7; i >= 0; --i) {
        bits.push_back((texto >> i) & 1);
    }
    return bits;
}

string binari_to_text(const vector<int>& bits) {
    string msg;
    for (size_t i = 0; i < bits.size(); i += 8) {
        char ch = 0;
        for (size_t j = 0; j < 8; ++j) {
            ch |= (bits[i + j] << (7 - j));
        }
        msg += ch;
    }
    return msg;
}
GeneratorKey::GeneratorKey(const vector<int>& key) : key(key), p10{ 1, 9, 8, 7, 4, 3, 2, 5, 6, 0 }, p8{ 0, 2, 3, 9, 4, 8, 3, 1 } {
    generateKey();
}

vector<int> GeneratorKey::shiftLeft(const vector<int>& input, int rotate) {
    vector<int> shiftBits(input.begin() + rotate, input.end());
    shiftBits.insert(shiftBits.end(), input.begin(), input.begin() + rotate);
    return shiftBits;
}

void GeneratorKey::generateKey() {
    auto p10Result = permutate(key, p10);
    auto shiftResult = shiftLeft(p10Result, 1);
    skey1 = permutate(shiftResult, p8);

    shiftResult = shiftLeft(shiftResult, 1);
    skey2 = permutate(shiftResult, p8);
}

SDES::SDES() : IP{ 1, 0, 5, 4, 7, 6, 3, 2 }, EP{ 0, 2, 1, 3, 3, 2, 0, 1 },
s0{
    {{1, 0}, {0, 1}, {1, 1}, {0, 0}},
    {{1, 1}, {0, 1}, {0, 0}, {1, 1}},
    {{0, 1}, {0, 0}, {1, 1}, {1, 0}},
    {{0, 0}, {0, 1}, {1, 1}, {0, 0}}
}, s1{
    {{1, 1}, {0, 0}, {0, 1}, {1, 0}},
    {{1, 1}, {0, 1}, {1, 1}, {0, 0}},
    {{0, 1}, {1, 1}, {1, 0}, {0, 0}},
    {{0, 0}, {0, 1}, {1, 0}, {1, 1}}
} {}

vector<int> SDES::encrypt(const vector<int>& input, const vector<int>& skey1, const vector<int>& skey2) {
    auto IPResult = permutate(input, IP);

    auto fxResult = fx(IPResult, skey1);
    auto switchResult = switchBits(fxResult.left, fxResult.right);

    fxResult = fx(switchResult, skey2);

    auto joinResult = join(fxResult.left, fxResult.right);
    auto ipInverse = getInversePermutation(IP);

    return permutate(joinResult, ipInverse);
}

vector<int> SDES::xorOperation(const vector<int>& i1, const vector<int>& i2) {
    vector<int> xorResult;
    for (size_t i = 0; i < i1.size(); ++i) {
        xorResult.push_back(i1[i] ^ i2[i]);
    }
    return xorResult;
}

pair<vector<int>, vector<int>> SDES::getLeftRight(const vector<int>& input) {
    size_t middle = input.size() / 2;
    vector<int> left(input.begin(), input.begin() + middle);
    vector<int> right(input.begin() + middle, input.end());
    return { left, right };
}

vector<int> SDES::sMap(const vector<int>& input, const vector<vector<vector<int>>>& _smap) {
    int x = (input[0] << 1) | input[3];
    int y = (input[1] << 1) | input[2];
    return _smap[x][y];
}

SDES::FxResult SDES::fx(const vector<int>& input, const vector<int>& key) {
    auto [left, right] = getLeftRight(input);
    auto rightResult = permutate(right, EP);
    auto rightPermutatedResult = xorOperation(rightResult, key);

    auto leftRight = getLeftRight(rightPermutatedResult);
    auto s0Result = sMap(leftRight.first, s0);
    auto s1Result = sMap(leftRight.second, s1);

    vector<int> sMapResult = s0Result;
    sMapResult.insert(sMapResult.end(), s1Result.begin(), s1Result.end());
    left = xorOperation(sMapResult, left);

    return { left, right };
}

vector<int> SDES::switchBits(const vector<int>& left, const vector<int>& right) {
    vector<int> switched = right;
    switched.insert(switched.end(), left.begin(), left.end());
    return switched;
}

vector<int> SDES::join(const vector<int>& left, const vector<int>& right) {
    vector<int> joined = left;
    joined.insert(joined.end(), right.begin(), right.end());
    return joined;
}
