#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int T;scanf("%d",&T);while(T--){ll a,b,c;scanf("%lld %lld %lld",&a,&b,&c);printf("%lld\n",min(min(a,c),(a+b+c)/3));}return 0;}
