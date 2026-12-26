#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, Q;
    cin >> N >> Q;

    vector<char> frozen(N + 1, 'a');
    vector<int> freeSince(N + 1, 0);
    vector<bool> tile(N + 1, false);

    char cur = 'a';
    int lastType2 = 0;

    for (int q = 1; q <= Q; q++) {
        int type;
        cin >> type;
        if (type == 1) {
            int X;
            cin >> X;
            if (!tile[X]) {
                char now = (lastType2 > freeSince[X]) ? cur : frozen[X];
                frozen[X] = now;
                tile[X] = true;
            } else {
                tile[X] = false;
                freeSince[X] = q;
            }
        } else {
            char C;
            cin >> C;
            cur = C;
            lastType2 = q;
        }
    }

    string ans(N, 'a');
    for (int i = 1; i <= N; i++) {
        if (tile[i]) {
            ans[i - 1] = frozen[i];
        } else if (lastType2 > freeSince[i]) {
            ans[i - 1] = cur;
        } else {
            ans[i - 1] = frozen[i];
        }
    }
    cout << ans << "\n";
    return 0;
}
