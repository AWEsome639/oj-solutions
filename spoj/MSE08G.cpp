#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const ll LIM = 1000000000000LL;

vector<ll> luckyNums;
vector<ll> veryLucky;

void genLucky(ll x) {
    if (x > LIM) return;
    luckyNums.push_back(x);
    genLucky(x * 10 + 4);
    genLucky(x * 10 + 7);
}

void dfs(ll prod, int start) {
    for (int i = start; i < (int)luckyNums.size(); ++i) {
        ll v = luckyNums[i];
        if (prod > LIM / v) break;

        ll nextProd = prod * v;
        veryLucky.push_back(nextProd);
        dfs(nextProd, i);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    genLucky(4);
    genLucky(7);
    sort(luckyNums.begin(), luckyNums.end());

    veryLucky.reserve(400000);
    dfs(1, 0);

    sort(veryLucky.begin(), veryLucky.end());
    veryLucky.erase(unique(veryLucky.begin(), veryLucky.end()), veryLucky.end());
    vector<ll> all(veryLucky.begin(), veryLucky.end());

    int T;
    cin >> T;

    while (T--) {
        ll A, B;
        cin >> A >> B;

        ll ans = upper_bound(all.begin(), all.end(), B)
               - lower_bound(all.begin(), all.end(), A);

        cout << ans << '\n';
    }

    return 0;
}
