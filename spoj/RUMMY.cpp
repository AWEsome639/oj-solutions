#include <bits/stdc++.h>
using namespace std;

// RUMMY - Help Vishnu with his points
// 13 cards, one rank is Joker. Minimise remaining points after discarding trios/sequences.

int jkRank;
int cnt[14];
unordered_map<string,int> memo;

int pointOf(int r) {
    if (r == jkRank) return 0;
    if (r == 1 || r >= 11) return 10; // A,J,Q,K
    return r;                          // 2..10
}

const int HIGH[4] = {11,12,13,1};

int remPoints() {
    int s = 0;
    for (int r = 1; r <= 13; ++r) s += cnt[r] * pointOf(r);
    return s;
}

string key() {
    string k;
    for (int r = 1; r <= 13; ++r) k += char(cnt[r]);
    return k;
}

int dfs() {
    int rem = remPoints();
    if (rem == 0) return 0;
    string k = key();
    auto it = memo.find(k);
    if (it != memo.end()) return it->second;

    int best = rem;
    int jk = cnt[jkRank];

    // trios: three plain same rank, or three jokers; jokers cannot complete a plain trio
    for (int r = 1; r <= 13; ++r) {
        if (cnt[r] >= 3) {
            cnt[r] -= 3;
            best = min(best, dfs());
            cnt[r] += 3;
            if (best == 0) break;
        }
    }
    if (best != 0) {
        // plain linear intervals: A 2 3 ... 10 J Q K
        for (int l = 1; l <= 13 && best != 0; ++l) {
            for (int r = l; r <= 13 && best != 0; ++r) {
                int L = r - l + 1;
                if (L < 3) continue;
                int need = 0;
                for (int x = l; x <= r; ++x)
                    if (x == jkRank || cnt[x] == 0) ++need;
                if (need > jk) continue;
                int backup[14];
                memcpy(backup, cnt, sizeof(cnt));
                for (int x = l; x <= r; ++x) {
                    if (x == jkRank || cnt[x] == 0) --cnt[jkRank];
                    else --cnt[x];
                }
                best = min(best, dfs());
                memcpy(cnt, backup, sizeof(cnt));
            }
        }
        // high order J Q K A sub-intervals length >=3
        for (int l = 0; l < 4 && best != 0; ++l) {
            for (int r = l; r < 4 && best != 0; ++r) {
                int L = r - l + 1;
                if (L < 3) continue;
                int need = 0;
                for (int i = l; i <= r; ++i) {
                    int x = HIGH[i];
                    if (x == jkRank || cnt[x] == 0) ++need;
                }
                if (need > jk) continue;
                int backup[14];
                memcpy(backup, cnt, sizeof(cnt));
                for (int i = l; i <= r; ++i) {
                    int x = HIGH[i];
                    if (x == jkRank || cnt[x] == 0) --cnt[jkRank];
                    else --cnt[x];
                }
                best = min(best, dfs());
                memcpy(cnt, backup, sizeof(cnt));
            }
        }
    }
    memo[k] = best;
    return best;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        for (int r = 1; r <= 13; ++r) cnt[r] = 0;
        vector<int> cards(13);
        for (int i = 0; i < 13; ++i) cin >> cards[i];
        cin >> jkRank;
        for (int x : cards) cnt[x]++;
        memo.clear();
        cout << dfs() << '\n';
    }
    return 0;
}
