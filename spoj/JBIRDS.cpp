#include <bits/stdc++.h>
using namespace std;

// Dynamic bitset using uint64_t words
struct Bitset {
    vector<uint64_t> bits;
    int size;

    Bitset(int n) : size(n) {
        bits.assign((n + 63) / 64, 0);
    }

    void set(int pos) {
        bits[pos / 64] |= 1ULL << (pos % 64);
    }

    bool test(int pos) const {
        return (bits[pos / 64] >> (pos % 64)) & 1ULL;
    }

    // In-place shift-or: *this |= (*this << k)
    void shift_or(int k) {
        if (k == 0) return;
        int word_shift = k / 64;
        int bit_shift = k % 64;
        int nwords = bits.size();
        if (word_shift >= nwords) return;
        // Prepare shifted copy
        vector<uint64_t> shifted(nwords, 0);
        for (int i = nwords - 1; i >= word_shift; --i) {
            uint64_t val = bits[i - word_shift];
            shifted[i] |= val << bit_shift;
            if (bit_shift && i - word_shift - 1 >= 0)
                shifted[i] |= bits[i - word_shift - 1] >> (64 - bit_shift);
        }
        // Or into self
        for (int i = 0; i < nwords; ++i)
            bits[i] |= shifted[i];
    }
};

int main() {
    int N;
    scanf("%d", &N);
    vector<int> w(N);
    int T = 0;
    vector<int> cnt(1001, 0);
    for (int i = 0; i < N; ++i) {
        scanf("%d", &w[i]);
        cnt[w[i]]++;
        T += w[i];
    }
    Bitset bs(T + 1);
    bs.set(0);
    // For each weight, process by binary splitting the count
    for (int wi = 1; wi <= 1000; ++wi) {
        int c = cnt[wi];
        if (c == 0) continue;
        int p = 1;
        while (c > 0) {
            int m = min(p, c);
            bs.shift_or(m * wi);
            c -= m;
            p <<= 1;
        }
    }
    int half = T / 2;
    int res = 0;
    for (int s = half; s >= 0; --s) {
        if (bs.test(s)) {
            res = T - 2 * s;
            break;
        }
    }
    printf("%d\n", res);
    return 0;
}
