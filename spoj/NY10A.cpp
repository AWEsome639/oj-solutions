#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int P;
    if (!(cin >> P)) return 0;

    while (P--) {
        int N;
        string s;
        cin >> N >> s;

        // Count index is the binary value of the triple with H = 1, T = 0,
        // which matches the required order: TTT, TTH, THT, THH, HTT, HTH, HHT, HHH.
        int cnt[8] = {0, 0, 0, 0, 0, 0, 0, 0};

        int len = (int)s.size();
        for (int i = 0; i + 2 < len; ++i) {
            int idx = 0;
            for (int j = 0; j < 3; ++j) {
                idx <<= 1;
                if (s[i + j] == 'H') idx |= 1;
            }
            ++cnt[idx];
        }

        cout << N;
        for (int i = 0; i < 8; ++i) {
            cout << ' ' << cnt[i];
        }
        cout << '\n';
    }

    return 0;
}
