#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int n;ll M;int P;scanf("%d %lld %d",&n,&M,&P);
ll tot=0;for(int i=0;i<n;i++){ll d,v;scanf("%lld %lld",&d,&v);if(d<=M)tot+=v;}
printf("%lld\n",tot*(100-P)/100);return 0;}
