#include <cstdio>
#include <vector>
#include <algorithm>

typedef long long ll;

static ll gcdll(ll a, ll b) { while (b) { ll t = a % b; a = b; b = t; } return a; }

int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    std::vector<ll> curG, nxtG;
    std::vector<int> curC, nxtC;
    ll total = 0;
    for (int i = 0; i < N; i++) {
        ll a;
        scanf("%lld", &a);
        nxtG.clear(); nxtC.clear();
        nxtG.push_back(a); nxtC.push_back(1);
        for (size_t k = 0; k < curG.size(); k++) {
            ll g = gcdll(curG[k], a);
            if (nxtG.back() == g) nxtC.back() += curC[k];
            else { nxtG.push_back(g); nxtC.push_back(curC[k]); }
        }
        for (size_t k = 0; k < nxtG.size(); k++) total += nxtG[k] * (ll)nxtC[k];
        curG.swap(nxtG); curC.swap(nxtC);
    }
    printf("%lld\n", total);
    return 0;
}
