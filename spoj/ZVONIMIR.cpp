#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
typedef __uint128_t u128;
static ull mygcd(ull a, ull b){ while(b){ ull t=a%b; a=b; b=t;} return a; }
static ull mulmod(ull a, ull b, ull m){ return (u128)a*b % m; }
static ull powmod(ull a, ull e, ull m){ ull r=1%m; a%=m; while(e){ if(e&1) r=mulmod(r,a,m); a=mulmod(a,a,m); e>>=1;} return r; }
static bool isPrime(ull n){
    if(n<2) return false;
    for(ull p: {2ULL,3ULL,5ULL,7ULL,11ULL,13ULL,17ULL,19ULL,23ULL,29ULL,31ULL,37ULL}){ if(n%p==0) return n==p; }
    ull d=n-1; int s=0; while(!(d&1)){ d>>=1; s++; }
    for(ull a: {2ULL,325ULL,9375ULL,28178ULL,450775ULL,9780504ULL,1795265022ULL}){
        if(a%n==0) continue;
        ull x=powmod(a,d,n); if(x==1||x==n-1) continue;
        bool comp=true; for(int r=1;r<s;r++){ x=mulmod(x,x,n); if(x==n-1){ comp=false; break; } }
        if(comp) return false;
    }
    return true;
}
static mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
static ull pollard(ull n){
    if(n%2==0) return 2; if(n%3==0) return 3;
    while(true){
        ull c = rng()%(n-1)+1;
        ull y = rng()%(n-1)+1;
        ull m = 128;
        ull g=1, r=1, q=1, x=0, ys=0;
        auto f=[&](ull v){ return (mulmod(v,v,n)+c)%n; };
        while(g==1){
            x=y;
            for(ull i=0;i<r;i++) y=f(y);
            for(ull k=0;k<r && g==1;k+=m){
                ys=y;
                for(ull i=0;i<min(m,r-k);i++){ y=f(y); ull diff = x>y? x-y : y-x; q=mulmod(q,diff,n); }
                g=mygcd(q,n);
            }
            r<<=1;
        }
        if(g==n){
            do{ ys=f(ys); ull diff = x>ys? x-ys : ys-x; g=mygcd(diff,n); }while(g==1);
        }
        if(g!=n) return g;
    }
}
static void factor(ull n, vector<ull>& res){
    if(n==1) return;
    if(isPrime(n)){ res.push_back(n); return; }
    ull d=pollard(n);
    factor(d,res); factor(n/d,res);
}
static vector<ull> unique_primes(ull n){
    vector<ull> res; factor(n,res); sort(res.begin(),res.end()); res.erase(unique(res.begin(),res.end()),res.end()); return res;
}
static map<ull,ull> ordCache;
static ull multOrder(ull m1){
    if(m1==1) return 1;
    auto it=ordCache.find(m1); if(it!=ordCache.end()) return it->second;
    ull mod=9*m1;
    ull phi=mod;
    for(ull p: unique_primes(mod)) phi = phi/p*(p-1);
    ull ord=phi;
    for(ull q: unique_primes(phi)){ while(ord%q==0 && powmod(10,ord/q,mod)==1) ord/=q; }
    ordCache[m1]=ord; return ord;
}
int main(){
    vector<ull> qs; ull K;
    // read tokens as strings to be safe
    string tok;
    while(cin>>tok){ bool ok=true; ull v=0; for(char c: tok){ if(c<'0'||c>'9'){ok=false;break;} v=v*10+(c-'0'); } if(ok) qs.push_back(v); }
    for(ull kk: qs){
        if(kk==0) continue;
        ull k=kk; int a=0,b=0;
        while(k%2==0){k/=2;a++;} while(k%5==0){k/=5;b++;}
        if(a>3||b>1){ printf("Impossible\n"); continue; }
        ull g=1; for(int i=0;i<a;i++) g*=2; for(int i=0;i<b;i++) g*=5;
        ull m=k; bool found=false; ull bestL=0,bestD=0;
        for(ull d=1;d<=9;d++){
            if(d%g!=0) continue;
            ull e=d/g; ull m1=m/mygcd(m,e);
            ull l=multOrder(m1);
            if(!found || l<bestL || (l==bestL && d<bestD)){ found=true; bestL=l; bestD=d; }
        }
        if(!found) printf("Impossible\n"); else printf("%llu %llu\n", bestD, bestL);
    }
    return 0;
}
