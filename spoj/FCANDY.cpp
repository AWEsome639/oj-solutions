#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    if (!(cin >> N)) return 0;

    vector<int> chunks; // values after binary splitting of multiplicities
    long long total = 0;

    for (int i = 0; i < N; ++i) {
        int k, c;
        cin >> k >> c;
        total += (long long)k * c;

        int block = 1;
        while (k > 0) {
            int take = min(block, k);
            chunks.push_back(take * c);
            k -= take;
            block <<= 1;
        }
    }

    int S = (int)total;
    int words = S / 64 + 2;
    vector<unsigned long long> bits(words, 0ULL);
    bits[0] = 1ULL;

    int reach = 0;
    for (int v : chunks) {
        int wordShift = v >> 6;
        int bitShift = v & 63;
        int newReach = min(S, reach + v);
        int hi = newReach >> 6;

        // In-place update: bits |= bits << v, scanning from high to low.
        for (int i = hi; i >= 0; --i) {
            int j = i - wordShift;
            unsigned long long shifted = 0ULL;
            if (j >= 0) {
                shifted = bits[j] << bitShift;
                if (bitShift != 0 && j - 1 >= 0) {
                    shifted |= bits[j - 1] >> (64 - bitShift);
                }
            }
            bits[i] |= shifted;
        }

        reach = newReach;
    }

    int half = S / 2;
    int best = 0;
    for (int s = half; s >= 0; --s) {
        if ((bits[s >> 6] >> (s & 63)) & 1ULL) {
            best = s;
            break;
        }
    }

    cout << (S - 2 * best) << '\n';
    return 0;
}
