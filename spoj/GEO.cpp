#include <bits/stdc++.h>
using namespace std;
int main(){int T;if(scanf("%d",&T)!=1)return 0;while(T--){long long a,b,c;scanf("%lld %lld %lld",&a,&b,&c);__int128 cc=(__int128)c*c;__int128 den=(__int128)2*(a<0?-a:a)*(b<0?-b:b);long long ans=(long long)(cc/den);printf("%lld\n",ans);}return 0;}
