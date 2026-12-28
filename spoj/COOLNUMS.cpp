#include <bits/stdc++.h>
using namespace std;

using u128 = unsigned __int128;

struct PairHash {
    size_t operator()(const pair<int, u128>& p) const {
        uint64_t lo = (uint64_t)p.second;
        uint64_t hi = (uint64_t)(p.second >> 64);
        uint64_t h = lo ^ (hi + 0x9e3779b97f4a7c15ULL + (lo<<6) + (lo>>2));
        return ((size_t)h) ^ ((size_t)p.first << 32);
    }
};

static unordered_map<pair<int, u128>, long long, PairHash> memo;

inline u128 addDigit(u128 mask, int d) {
    return mask | (mask << d);
}

inline bool isCool(u128 mask) {
    uint64_t lo = (uint64_t)mask;
    uint64_t hi = (uint64_t)(mask >> 64);
    int S;
    if (hi) S = 128 - __builtin_clzll(hi);
    else S = 64 - __builtin_clzll(lo);
    S -= 1; // highest set bit index = total digit sum
    if (S & 1) return false;
    int half = S >> 1;
    if (half < 64) return (lo >> half) & 1ULL;
    return (hi >> (half - 64)) & 1ULL;
}

long long ways(int rem, u128 mask) {
    if (rem == 0) return isCool(mask) ? 1 : 0;
    auto key = make_pair(rem, mask);
    auto it = memo.find(key);
    if (it != memo.end()) return it->second;
    long long res = 0;
    for (int d = 0; d <= 9; ++d) {
        res += ways(rem - 1, addDigit(mask, d));
    }
    memo[key] = res;
    return res;
}

long long countUpTo(unsigned int X) {
    if (X < 1) return 0;
    string s = to_string(X);
    int L = (int)s.size();
    long long ans = 0;
    // numbers with fewer digits
    for (int len = 1; len < L; ++len) {
        for (int d = 1; d <= 9; ++d) {
            ans += ways(len - 1, addDigit(1, d));
        }
    }
    // same length
    u128 mask = 1;
    for (int pos = 0; pos < L; ++pos) {
        int lim = s[pos] - '0';
        int lo = (pos == 0) ? 1 : 0;
        for (int d = lo; d < lim; ++d) {
            ans += ways(L - 1 - pos, addDigit(mask, d));
        }
        mask = addDigit(mask, lim);
    }
    if (isCool(mask)) ans++; // X itself
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    unsigned int A, B;
    while (cin >> A >> B) {
        if (A == 0 && B == 0) break;
        long long res = countUpTo(B) - countUpTo(A - 1);
        cout << res << '\n';
    }
    return 0;
}
