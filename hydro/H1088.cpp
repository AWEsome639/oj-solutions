#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;
ull mygcd(ull a, ull b){ while(b){ ull t = a % b; a = b; b = t; } return a; }
ull mulmod(ull a, ull b, ull m){ return (ull)((__int128)a * b % m); }
ull powmod(ull a, ull b, ull m){ ull r = 1 % m; a %= m; while(b){ if(b & 1) r = mulmod(r, a, m); a = mulmod(a, a, m); b >>= 1; } return r; }
bool isPrime(ull n){
    if(n < 2) return false;
    for(ull p : {2ULL,3ULL,5ULL,7ULL,11ULL,13ULL,17ULL,19ULL,23ULL,29ULL,31ULL,37ULL}){
        if(n % p == 0) return n == p;
    }
    ull d = n - 1; int s = 0;
    while((d & 1) == 0){ d >>= 1; ++s; }
    for(ull a : {2ULL,3ULL,5ULL,7ULL,11ULL,13ULL,17ULL,19ULL,23ULL,29ULL,31ULL,37ULL}){
        ull x = powmod(a, d, n);
        if(x == 1 || x == n - 1) continue;
        bool ok = false;
        for(int r = 1; r < s; ++r){ x = mulmod(x, x, n); if(x == n - 1){ ok = true; break; } }
        if(!ok) return false;
    }
    return true;
}
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
ull pollard(ull n){
    if(n % 2 == 0) return 2;
    if(n % 3 == 0) return 3;
    while(true){
        ull c = rng() % (n - 1) + 1;
        ull x = rng() % (n - 2) + 2, y = x, d = 1;
        while(d == 1){
            x = (mulmod(x, x, n) + c) % n;
            y = (mulmod(y, y, n) + c) % n;
            y = (mulmod(y, y, n) + c) % n;
            ull diff = x > y ? x - y : y - x;
            d = mygcd(diff, n);
        }
        if(d != n) return d;
    }
}
void factor(ull n, map<ull,int>& f){
    if(n == 1) return;
    if(isPrime(n)){ f[n]++; return; }
    ull d = pollard(n);
    factor(d, f);
    factor(n / d, f);
}
long long tau(ull n){
    if(n == 1) return 1;
    map<ull,int> f;
    factor(n, f);
    long long r = 1;
    for(auto &p : f) r *= (p.second + 1);
    return r;
}
int main(){
    ull N;
    if(!(cin >> N)) return 0;
    vector<ull> divs;
    divs.push_back(1);
    ull x = N;
    for(ull p = 2; p * p <= x; p += (p == 2 ? 1 : 2)){
        if(x % p == 0){
            int e = 0;
            while(x % p == 0){ x /= p; ++e; }
            size_t sz = divs.size();
            ull mul = 1;
            for(int k = 1; k <= e; ++k){
                mul *= p;
                for(size_t i = 0; i < sz; ++i) divs.push_back(divs[i] * mul);
            }
        }
    }
    if(x > 1){
        size_t sz = divs.size();
        for(size_t i = 0; i < sz; ++i) divs.push_back(divs[i] * x);
    }
    unsigned long long ans = 1;
    for(ull d : divs) if(d >= 2) ans += (unsigned long long)tau(d - 1);
    printf("%llu\n", ans);
    return 0;
}
