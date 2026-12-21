#include <bits/stdc++.h>
using namespace std;
int main(){int n;scanf("%d",&n);__int128 s=0,sq=0;for(int i=0;i<n;i++){long long x;scanf("%lld",&x);s+=x;sq+=(__int128)x*x;}__int128 ans=(s*s-sq)/2;printf("%lld\n",(long long)ans);return 0;}
