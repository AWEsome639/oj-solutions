#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

ll pairSum(vector<ll> a) {
    int n = (int)a.size();
    sort(a.begin(), a.end());
    ll res = 0;
    for (int i = 0; i < n; i++) {
        res += a[i] * (2LL * i - n + 1);
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int R, C;
    cin >> R >> C;
    vector<ll> mu, mv, su, sv;
    for (int r = 0; r < R; r++) {
        string row; cin >> row;
        for (int c = 0; c < C; c++) {
            if (row[c] == 'M') { mu.push_back(r + c); mv.push_back(r - c); }
            else if (row[c] == 'S') { su.push_back(r + c); sv.push_back(r - c); }
        }
    }
    ll ansM = (pairSum(mu) + pairSum(mv)) / 2;
    ll ansS = (pairSum(su) + pairSum(sv)) / 2;
    cout << ansM << ' ' << ansS << '\n';
    return 0;
}
// Time: O(RC log RC), Memory: O(RC)
