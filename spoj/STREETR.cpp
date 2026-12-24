#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static ll gcdll(ll a, ll b) { while (b) { ll t = a % b; a = b; b = t; } return a; }
int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    vector<ll> x(N);
    for (int i = 0; i < N; ++i) scanf("%lld", &x[i]);
    sort(x.begin(), x.end());
    ll g = 0;
    for (int i = 1; i < N; ++i) g = gcdll(g, x[i] - x[i - 1]);
    ll totalSlots = (x.back() - x.front()) / g + 1;
    printf("%lld\n", totalSlots - N);
    return 0;
}
