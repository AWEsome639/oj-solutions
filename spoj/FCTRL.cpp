#include <bits/stdc++.h>
using namespace std;
int main(){int t;scanf("%d",&t);while(t--){long long n;scanf("%lld",&n);long long s=0;while(n){n/=5;s+=n;}printf("%lld\n",s);}return 0;}
