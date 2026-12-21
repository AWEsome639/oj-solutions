#include <bits/stdc++.h>
using namespace std;
long long modpow(long long a,long long b,long long m){long long r=1%m;a%=m;while(b){if(b&1)r=r*a%m;a=a*a%m;b>>=1;}return r;}
int main(){int t;scanf("%d",&t);while(t--){long long a,b;scanf("%lld %lld",&a,&b);printf("%lld\n",modpow(a,b,10));}return 0;}
