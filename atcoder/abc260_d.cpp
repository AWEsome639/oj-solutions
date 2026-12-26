#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, K;
    scanf("%d %d", &N, &K);
    vector<int> P(N);
    for (int i = 0; i < N; i++) scanf("%d", &P[i]);

    // answer[i] = move number when card with value i+1 is eaten, or -1
    vector<int> ans(N, -1);

    // For each pile on the table, we store the topmost card value and the pile size.
    // We use a set of pairs (top_value, pile_id) to find the smallest top >= X.
    // Each pile is a vector of card values (from bottom to top).
    struct Pile {
        vector<int> cards;
    };
    vector<Pile> piles;
    // set of (top_value, pile_index)
    set<pair<int, int>> active;

    for (int move = 0; move < N; move++) {
        int X = P[move];
        // find smallest top >= X
        auto it = active.lower_bound({X, -1});
        int pile_idx;
        if (it == active.end()) {
            // new pile
            pile_idx = piles.size();
            piles.push_back({{X}});
            active.insert({X, pile_idx});
        } else {
            pile_idx = it->second;
            int old_top = it->first;
            active.erase(it);
            piles[pile_idx].cards.push_back(X);
            active.insert({X, pile_idx});
        }
        // check if pile size == K
        if ((int)piles[pile_idx].cards.size() == K) {
            // eat all cards in this pile
            for (int v : piles[pile_idx].cards) {
                ans[v - 1] = move + 1;
            }
            active.erase({piles[pile_idx].cards.back(), pile_idx});
            piles[pile_idx].cards.clear();
        }
    }

    for (int i = 0; i < N; i++) {
        printf("%d\n", ans[i]);
    }
    return 0;
}
