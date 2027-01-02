#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static ll NA; static long double XD, YD;
static unordered_map<long long, long double> memo;
static long double f(ll n){
    if (n == 0) return 0.0L;
    unordered_map<long long, long double>::iterator it = memo.find(n);
    if (it != memo.end()) return it->second;
    long double best = XD + f(n / NA);
    long double s = 0.0L;
    for (int b = 2; b <= 6; b++) s += f(n / b);
    long double dice = (6.0L * YD + s) / 5.0L;
    long double r = min(best, dice);
    memo[n] = r;
    return r;
}
int main(){
    ll N, A, X, Y; if (scanf("%lld %lld %lld %lld", &N, &A, &X, &Y) != 4) return 0;
    NA = A; XD = (long double)X; YD = (long double)Y;
    memo.reserve(1 << 16);
    printf("%.15Lf\n", f(N));
    return 0;
}
