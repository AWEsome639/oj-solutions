#include <cstdio>
typedef long long ll;
static ll gcdll(ll a, ll b){ while (b) { ll t = a % b; a = b; b = t; } return a; }
int main(){
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        ll N, K;
        if (scanf("%lld %lld", &N, &K) != 2) break;
        bool ok;
        if (N % 4 == 0) ok = false;
        else { ll g = gcdll(N, K); ok = ((g & (g - 1)) == 0); }
        puts(ok ? "Yes" : "No");
    }
    return 0;
}
