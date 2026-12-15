#include <bits/stdc++.h>
using namespace std;

static inline int popcount64(uint64_t x) {
    x = x - ((x >> 1) & 0x5555555555555555ULL);
    x = (x & 0x3333333333333333ULL) + ((x >> 2) & 0x3333333333333333ULL);
    x = (x + (x >> 4)) & 0x0F0F0F0F0F0F0F0FULL;
    return (int)((x * 0x0101010101010101ULL) >> 56);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n;
    int m;
    cin >> n >> m;

    vector<long long> s(m);
    for (int i = 0; i < m; ++i) cin >> s[i];

    sort(s.begin(), s.end());
    s.erase(unique(s.begin(), s.end()), s.end());

    if (!s.empty() && s[0] == 1) {
        cout << n - 2 << '\n';
        return 0;
    }

    vector<long long> keep;
    for (long long x : s) {
        bool redundant = false;
        for (long long y : keep) {
            if (x % y == 0) {
                redundant = true;
                break;
            }
        }
        if (!redundant) keep.push_back(x);
    }
    s.swap(keep);

    size_t words = (size_t)(n / 64 + 1);
    uint64_t* good = new uint64_t[words]();

    for (long long d : s) {
        if (d <= 64) {
            int step = (int)(64 % d);
            uint64_t mask[64];
            for (int r = 0; r < (int)d; ++r) {
                int first = (int)((d - r) % d);
                uint64_t cur = 0;
                for (int i = first; i < 64; i += (int)d) {
                    cur |= 1ULL << i;
                }
                mask[r] = cur;
            }
            int rem = 0;
            for (size_t w = 0; w < words; ++w) {
                good[w] |= mask[rem];
                rem += step;
                if (rem >= (int)d) rem -= (int)d;
            }
        } else {
            for (long long x = d; x <= n; x += d) {
                good[x >> 6] |= 1ULL << (x & 63);
            }
        }
    }

    int last_bits = (int)(n & 63);
    if (last_bits != 63) {
        good[words - 1] &= ((1ULL << (last_bits + 1)) - 1);
    }

    long long answer = 0;
    uint64_t prev2 = 0, prev1 = 0;

    for (size_t w = 0; w < words; ++w) {
        uint64_t cur = good[w];

        uint64_t inside = cur & (cur >> 1) & (cur >> 2);
        answer += popcount64(inside);

        if (prev2 && prev1 && (cur & 1ULL)) ++answer;
        if (prev1 && (cur & 2ULL) && (cur & 1ULL)) ++answer;

        prev2 = (cur >> 62) & 1ULL;
        prev1 = cur >> 63;
    }

    cout << answer << '\n';

    delete[] good;
    return 0;
}
