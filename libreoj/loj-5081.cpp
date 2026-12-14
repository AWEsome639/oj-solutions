#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, s;
    cin >> n >> s;
    vector<ll> L(n), R(n), diff(n);
    ll base = 0;
    for (int i = 1; i <= n - 1; ++i) {
        cin >> L[i] >> R[i];
        diff[i] = L[i] - R[i];
        base += R[i];
    }
    vector<int> idx(n - 1);
    for (int i = 0; i < n - 1; ++i) idx[i] = i + 1;
    int need = s - 1;
    nth_element(idx.begin(), idx.begin() + need, idx.end(),
        [&](int a, int b) { return diff[a] < diff[b]; });
    vector<char> isLeft(n, 0);
    ll extra = 0;
    for (int i = 0; i < need; ++i) {
        isLeft[idx[i]] = 1;
        extra += diff[idx[i]];
    }
    cout << base + extra << "\n";
    int l = s, r = s;
    cout << s;
    for (int i = 1; i <= n - 1; ++i) {
        if (isLeft[i]) { --l; cout << " " << l; }
        else { ++r; cout << " " << r; }
    }
    cout << "\n";
    return 0;
}
// Time: O(n), Memory: O(n)
