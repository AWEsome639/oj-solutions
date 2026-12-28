#include <bits/stdc++.h>
using namespace std;

using Bitset = array<uint64_t, 5>;

static inline bool is_subset(const Bitset& a, const Bitset& b) {
    // a subset of b
    for (int i = 0; i < 5; ++i) {
        if ((a[i] & ~b[i]) != 0) return false;
    }
    return true;
}

static inline bool equal_bitset(const Bitset& a, const Bitset& b) {
    for (int i = 0; i < 5; ++i) {
        if (a[i] != b[i]) return false;
    }
    return true;
}

static inline void or_bitset(Bitset& a, const Bitset& b) {
    for (int i = 0; i < 5; ++i) a[i] |= b[i];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    while (cin >> n >> m) {
        if (n == 0 && m == 0) break;

        vector<Bitset> materials;
        materials.reserve(m);

        for (int i = 0; i < m; ++i) {
            int k;
            cin >> k;
            Bitset bs{};
            for (int j = 0; j < k; ++j) {
                int id;
                cin >> id;
                --id; // 0-based
                bs[id / 64] |= (1ULL << (id % 64));
            }
            materials.push_back(bs);
        }

        // distinct sets with multiplicities
        vector<Bitset> distinct;
        vector<int> cnt;
        for (const auto& bs : materials) {
            bool found = false;
            for (size_t i = 0; i < distinct.size(); ++i) {
                if (equal_bitset(distinct[i], bs)) {
                    cnt[i]++;
                    found = true;
                    break;
                }
            }
            if (!found) {
                distinct.push_back(bs);
                cnt.push_back(1);
            }
        }

        int d = (int)distinct.size();
        int irreducible = 0;

        for (int i = 0; i < d; ++i) {
            Bitset uni{};
            for (int j = 0; j < d; ++j) {
                if (i == j) continue;
                if (is_subset(distinct[j], distinct[i]) && !equal_bitset(distinct[j], distinct[i])) {
                    or_bitset(uni, distinct[j]);
                }
            }
            if (!equal_bitset(uni, distinct[i])) {
                irreducible++;
            }
        }

        int ans = m - irreducible;
        cout << ans << '\n';
    }

    return 0;
}
