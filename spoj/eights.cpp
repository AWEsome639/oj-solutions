#include <bits/stdc++.h>
using namespace std;
int main(){int t;if(scanf("%d",&t)!=1)return 0;long long off[4]={192,442,692,942};while(t--){long long k;scanf("%lld",&k);long long ans=((k-1)/4)*1000+off[(k-1)%4];printf("%lld\n",ans);}return 0;}
