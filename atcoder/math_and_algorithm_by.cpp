#include <bits/stdc++.h>
typedef long long ll;typedef __int128 i128;
int main(){ll a,b,c;if(scanf("%lld %lld %lld",&a,&b,&c)!=3)return 0;
if(c==1){printf("No\n");return 0;}
i128 p=1;bool big=false;
for(ll i=0;i<b;i++){p*=c;if(p>(i128)a){big=true;break;}}
printf(big?"Yes\n":"No\n");return 0;}
