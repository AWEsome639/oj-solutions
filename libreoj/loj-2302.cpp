#include <bits/stdc++.h>
using namespace std;

// Big non-negative binary integer stored as sparse 64-bit words in an ordered map.
map<long long, unsigned long long> mp;

static void add_word(long long w, unsigned long long v) {
    while (v) {
        auto it = mp.find(w);
        if (it == mp.end()) {
            mp[w] = v;
            return;
        }
        unsigned long long sum = it->second + v;
        if (sum < it->second) { // carry out
            it->second = sum;
            if (sum == 0) mp.erase(it);
            v = 1;
            ++w;
        } else {
            it->second = sum;
            return;
        }
    }
}

static void sub_word(long long w, unsigned long long v) {
    while (v) {
        auto it = mp.find(w);
        if (it == mp.end()) {
            mp[w] = 0ULL - v;
            return;
        }
        if (it->second >= v) {
            it->second -= v;
            if (it->second == 0) mp.erase(it);
            return;
        }
        // borrow: current word becomes 2^64 - (v - word)
        it->second = it->second - v;
        v = 1;
        ++w;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    int t1, t2, t3;
    cin >> n >> t1 >> t2 >> t3;
    while (n--) {
        int op;
        cin >> op;
        if (op == 1) {
            long long a;
            long long b;
            cin >> a >> b;
            long long w = b / 64;
            int r = (int)(b % 64);
            unsigned long long av = (unsigned long long)(a < 0 ? -a : a);
            unsigned long long lo = av << r;
            unsigned long long hi = r ? (av >> (64 - r)) : 0ULL;
            if (a >= 0) {
                add_word(w, lo);
                if (hi) add_word(w + 1, hi);
            } else {
                sub_word(w, lo);
                if (hi) sub_word(w + 1, hi);
            }
        } else {
            long long k;
            cin >> k;
            long long w = k / 64;
            int r = (int)(k % 64);
            auto it = mp.find(w);
            unsigned long long val = (it == mp.end()) ? 0ULL : it->second;
            cout << ((val >> r) & 1ULL) << '\n';
        }
    }
    return 0;
}
