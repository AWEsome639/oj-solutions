#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Read input N
    uint64_t N;
    cin >> N;

    // Store positions of 1s in N (from least significant bit)
    vector<int> pos;
    for (int i = 0; i < 60; ++i) {
        if ((N >> i) & 1) {
            pos.push_back(i);
        }
    }

    // For each subset of the positions, construct the corresponding number
    int m = pos.size();
    uint64_t total = 1ULL << m;
    for (uint64_t mask = 0; mask < total; ++mask) {
        uint64_t x = 0;
        for (int j = 0; j < m; ++j) {
            if ((mask >> j) & 1) {
                x |= (1ULL << pos[j]);
            }
        }
        cout << x << '\n';
    }

    return 0;
}
