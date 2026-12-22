#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;
typedef __uint128_t u128;
static u64 mod_mul(u64 a,u64 b,u64 m){return (u128)a*b%m;}
static u64 mod_pow(u64 a,u64 d,u64 m){u64 r=1;while(d){if(d&1)r=mod_mul(r,a,m);a=mod_mul(a,a,m);d>>=1;}return r;}
static bool isPrime(u64 n){if(n<2)return false;for(u64 p:{2ULL,3ULL,5ULL,7ULL,11ULL,13ULL,17ULL,19ULL,23ULL,29ULL,31ULL,37ULL}){if(n%p==0)return n==p;}
 u64 d=n-1;int s=0;while(!(d&1)){d>>=1;s++;}
 for(u64 a:{2ULL,325ULL,9375ULL,28178ULL,450775ULL,9780504ULL,1795265022ULL}){if(a%n==0)continue;u64 x=mod_pow(a%n,d,n);if(x==1||x==n-1)continue;bool comp=true;for(int r=1;r<s;r++){x=mod_mul(x,x,n);if(x==n-1){comp=false;break;}}if(comp)return false;}
 return true;}
static u64 rng_state=88172645463325252ULL;
static u64 rnd(){rng_state^=rng_state<<7;rng_state^=rng_state>>9;return rng_state;}
static u64 pollard(u64 n){if(n%2==0)return 2;if(n%3==0)return 3;while(true){u64 c=rnd()%(n-1)+1;u64 x=rnd()%(n-2)+2,y=x,d=1;auto f=[&](u64 v){return (mod_mul(v,v,n)+c)%n;};while(d==1){x=f(x);y=f(f(y));u64 diff=x>y?x-y:y-x;d=std::gcd(diff,n);}if(d!=n)return d;}}
static void factor(u64 n,map<u64,int>&cnt){if(n==1)return;if(isPrime(n)){cnt[n]++;return;}u64 d=pollard(n);factor(d,cnt);factor(n/d,cnt);}
int main(){u64 K;while(scanf("%llu",&K)==1){map<u64,int> cnt;factor(K,cnt);u128 S=0;for(auto&kv:cnt)S+=(u128)kv.second*kv.first;if(S==0){puts("0");continue;}char buf[64];int p=0;string out;while(S>0){int d=S%10;out.push_back('0'+d);S/=10;}reverse(out.begin(),out.end());puts(out.c_str());}return 0;}
