#include <bits/stdc++.h>
using namespace std;
int main(){int n;if(scanf("%d",&n)!=1)return 0;long long ans=0;for(int d=1;d<=n;d++){if(n%d)continue;int x=d,c=0;for(int p=2;p*p<=x;p++){while(x%p==0){c++;x/=p;}}if(x>1)c++;ans+=c;}printf("%lld\n",ans);return 0;}
