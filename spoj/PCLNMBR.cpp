#include <cstdio>
typedef long long ll;
static ll gcdll(ll a, ll b){ while(b){ ll t=a%b; a=b; b=t; } return a; }
static ll lcmm(ll a, ll b){ return a / gcdll(a,b) * b; }
int main(){
    ll A,B,C;
    int Mq;
    if (scanf("%lld %lld %lld %d", &A, &B, &C, &Mq) != 4) return 0;
    ll L = lcmm(A,B);
    ll L3 = lcmm(L,C);
    int q;
    for (q = 0; q < Mq; q++) {
        ll N;
        if (scanf("%lld", &N) != 1) break;
        ll lo = 1, hi = 1;
        while (hi / A - hi / L + hi / L3 < N) hi *= 2;
        while (lo < hi) {
            ll mid = lo + (hi - lo) / 2;
            if (mid / A - mid / L + mid / L3 >= N) hi = mid; else lo = mid + 1;
        }
        printf("%lld\n", lo);
    }
    return 0;
}
