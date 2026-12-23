#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int c;
    cin >> c;
    while (c--) {
        map<string, int> losses;

        for (int i = 0; i < 16; ++i) {
            string t1, t2;
            int g1, g2;
            cin >> t1 >> t2 >> g1 >> g2;

            losses[t1] += 0;
            losses[t2] += 0;

            if (g1 > g2) {
                ++losses[t2];
            } else {
                ++losses[t1];
            }
        }

        for (const auto &entry : losses) {
            if (entry.second == 0) {
                cout << entry.first << '\n';
                break;
            }
        }
    }

    return 0;
}
