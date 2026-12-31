#include <bits/stdc++.h>
using namespace std;

// X = a^3 + a^2 b + a b^2 + b^3 = (a+b)(a^2+b^2)

int main(){
    long long N;
    if(!(cin >> N)) return 0;
    const long long LIM = 1000000LL;
    long long ans = LLONG_MAX;
    for(long long a = 0; a <= LIM; a++){
        long long lo = 0, hi = LIM;
        if((__int128)(a + hi) * ((__int128)a * a + (__int128)hi * hi) < (__int128)N) continue;
        while(lo < hi){
            long long mid = (lo + hi) / 2;
            __int128 x = (__int128)(a + mid) * ((__int128)a * a + (__int128)mid * mid);
            if(x >= (__int128)N) hi = mid; else lo = mid + 1;
        }
        __int128 x = (__int128)(a + lo) * ((__int128)a * a + (__int128)lo * lo);
        if(x < (__int128)ans) ans = (long long)x;
    }
    cout << ans << "\n";
    return 0;
}
