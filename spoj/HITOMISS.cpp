#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    for (int tc = 1; tc <= T; ++tc) {
        int P;
        cin >> P;
        deque<int> decks[10];
        int cnt[10];
        int last[10];
        for (int i = 0; i < P; ++i) {
            cnt[i] = 1;
            last[i] = 0;
        }
        for (int i = 0; i < 52; ++i) {
            int v;
            cin >> v;
            decks[0].push_back(v);
        }

        unordered_set<string> seen;
        bool unwinnable = false;

        while (true) {
            // serialize state
            string state;
            for (int i = 0; i < P; ++i) {
                for (int v : decks[i]) {
                    state.push_back((char)v);
                }
                state.push_back((char)0);
            }
            for (int i = 0; i < P; ++i) {
                state.push_back((char)cnt[i]);
            }
            if (seen.count(state)) {
                unwinnable = true;
                break;
            }
            seen.insert(state);

            // check if all empty
            bool all_empty = true;
            for (int i = 0; i < P; ++i) {
                if (!decks[i].empty()) {
                    all_empty = false;
                    break;
                }
            }
            if (all_empty) {
                break;
            }

            // passed cards
            int passed[10];
            for (int i = 0; i < P; ++i) passed[i] = 0;

            // each player acts
            for (int i = 0; i < P; ++i) {
                if (decks[i].empty()) continue;
                int top = decks[i].front();
                if (top == cnt[i]) {
                    decks[i].pop_front();
                    last[i] = top;
                    if (i == P - 1) {
                        // discard
                    } else {
                        passed[i + 1] = top;
                    }
                } else {
                    decks[i].pop_front();
                    decks[i].push_back(top);
                }
                cnt[i] = cnt[i] % 13 + 1;
            }

            // append passed cards
            for (int i = 1; i < P; ++i) {
                if (passed[i] != 0) {
                    decks[i].push_back(passed[i]);
                }
            }
        }

        cout << "Case " << tc << ": ";
        if (unwinnable) {
            cout << "unwinnable\n";
        } else {
            for (int i = 0; i < P; ++i) {
                if (i) cout << " ";
                cout << last[i];
            }
            cout << "\n";
        }
    }
    return 0;
}
