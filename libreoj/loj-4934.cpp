#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int maxExp(ll a, ll b, ll p) {
    int e = 0;
    ll pe = p;
    while (true) {
        ll first = (a + pe - 1) / pe * pe;
        if (first > b) break;
        ++e;
        if (pe > b / p) break;
        pe *= p;
    }
    return e;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll a, b;
    cin >> a >> b;
    int e2 = maxExp(a, b, 2);
    int e5 = maxExp(a, b, 5);
    cout << min(e2, e5) << '\n';
    return 0;
}
// Time: O(log a + log b), Memory: O(1)
