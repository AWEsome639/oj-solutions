#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;
static u64 mulmod(u64 a,u64 b,u64 m){return (__uint128_t)a*b%m;}
static u64 powmod(u64 a,u64 d,u64 m){u64 r=1;while(d){if(d&1)r=mulmod(r,a,m);a=mulmod(a,a,m);d>>=1;}return r;}
static bool isPrime(u64 n){if(n<2)return false;for(u64 p:{2ULL,3ULL,5ULL,7ULL,11ULL,13ULL,17ULL,19ULL,23ULL,29ULL,31ULL,37ULL}){if(n%p==0)return n==p;}u64 d=n-1;int s=0;while(!(d&1)){d>>=1;s++;}for(u64 a:{2ULL,3ULL,5ULL,7ULL,11ULL}){if(a%n==0)continue;u64 x=powmod(a%n,d,n);if(x==1||x==n-1)continue;bool comp=true;for(int r=1;r<s;r++){x=mulmod(x,x,n);if(x==n-1){comp=false;break;}}if(comp)return false;}return true;}
int main(){int T;if(scanf("%d",&T)!=1)return 0;string out;out.reserve((size_t)T*12);char buf[24];while(T--){u64 n;if(scanf("%llu",&n)!=1)break;u64 m=n+1;if(m>2&&m%2==0)m++;while(!isPrime(m))m+=2;int l=sprintf(buf,"%llu\n",m);out.append(buf,l);}fwrite(out.data(),1,out.size(),stdout);return 0;}
