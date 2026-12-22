#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){ll A,B,C;if(scanf("%lld %lld %lld",&A,&B,&C)!=3)return 0;ll r=1%C;A%=C;while(B>0){if(B&1)r=(__int128)r*A%C;A=(__int128)A*A%C;B>>=1;}printf("%lld\n",r);return 0;}
