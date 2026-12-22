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

static string tos128(__int128 v){ if(v==0) return "0"; string s; while(v>0){ s+=char('0'+v%10); v/=10; } reverse(s.begin(),s.end()); return s; }
int main(){int T;if(scanf("%d",&T)!=1)return 0;string out;bool first=true;while(T--){unsigned long long n;scanf("%llu",&n);vector<unsigned long long> fac;factor(n,fac);sort(fac.begin(),fac.end());
 if(!first) out+="\n";
 first=false;
 __int128 sigma=1;
 size_t i=0;bool anyprime=false;
 while(i<fac.size()){size_t j=i;while(j<fac.size()&&fac[j]==fac[i])j++;unsigned long long p=fac[i];int e=(int)(j-i);anyprime=true;
   char buf[64];int l=sprintf(buf,"%llu %d\n",p,e);out.append(buf,l);
   __int128 term=0,pk=1;for(int k=0;k<=e;k++){term+=pk;pk*=p;}
   sigma*=term;i=j;}
 char buf[64];int l=sprintf(buf,"Sum Of Divisiors: ");out.append(buf,l);out+=tos128(sigma);out+="\n";}
 fwrite(out.data(),1,out.size(),stdout);return 0;}
