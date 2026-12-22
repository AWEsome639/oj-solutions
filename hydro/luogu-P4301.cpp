#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int k;if(scanf("%d",&k)!=1)return 0;vector<ll> a(k);for(int i=0;i<k;i++)scanf("%lld",&a[i]);sort(a.begin(),a.end(),greater<ll>());
 ll bs[31]={0};ll removed=0;
 for(int i=0;i<k;i++){ll x=a[i];bool ins=false;for(int b=30;b>=0;b--){if(!((x>>b)&1))continue;if(!bs[b]){bs[b]=x;ins=true;break;}x^=bs[b];}if(!ins)removed+=a[i];}
 printf("%lld\n",removed);return 0;}
