#include <bits/stdc++.h>
using namespace std;
long long rev(long long x){long long r=0;while(x){r=r*10+x%10;x/=10;}return r;}
int main(){int t;scanf("%d",&t);while(t--){long long a,b;scanf("%lld %lld",&a,&b);printf("%lld\n",rev(rev(a)+rev(b)));}return 0;}
