#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, Q;
    cin >> N >> Q;

    // pigeon_pos[P]: current nest of pigeon P (1-based)
    vector<int> pigeon_pos(N + 1);
    // nest_cnt[H]: number of pigeons in nest H (1-based)
    vector<int> nest_cnt(N + 1);

    // Initialize: pigeon i in nest i
    for (int i = 1; i <= N; ++i) {
        pigeon_pos[i] = i;
        nest_cnt[i] = 1;
    }

    // Number of nests with more than one pigeon
    int multi_nest_cnt = 0;

    for (int q = 0; q < Q; ++q) {
        int type;
        cin >> type;
        if (type == 1) {
            int P, H;
            cin >> P >> H;
            int old_nest = pigeon_pos[P];

            // Remove pigeon P from old_nest
            // If old_nest had >1 pigeons before, and now becomes 1, decrease counter
            if (nest_cnt[old_nest] == 2) {
                --multi_nest_cnt;
            }
            --nest_cnt[old_nest];

            // Add pigeon P to nest H
            // If nest H had 1 pigeon before, and now becomes 2, increase counter
            if (nest_cnt[H] == 1) {
                ++multi_nest_cnt;
            }
            ++nest_cnt[H];

            pigeon_pos[P] = H;
        } else if (type == 2) {
            cout << multi_nest_cnt << '\n';
        }
    }

    return 0;
}
