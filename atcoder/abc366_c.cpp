#include <bits/stdc++.h>
using namespace std;

// Maximum value of x is 1e6
const int MAX_X = 1000000 + 5;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int Q;
    cin >> Q;

    // cnt[x]: number of balls with integer x in the bag
    vector<int> cnt(MAX_X, 0);
    // num_diff: number of different integers in the bag
    int num_diff = 0;

    for (int i = 0; i < Q; ++i) {
        int t;
        cin >> t;
        if (t == 1) {
            int x;
            cin >> x;
            if (cnt[x] == 0) {
                num_diff++;
            }
            cnt[x]++;
        } else if (t == 2) {
            int x;
            cin >> x;
            cnt[x]--;
            if (cnt[x] == 0) {
                num_diff--;
            }
        } else if (t == 3) {
            cout << num_diff << '\n';
        }
    }

    return 0;
}
