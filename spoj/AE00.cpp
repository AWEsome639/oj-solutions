#include <bits/stdc++.h>
using namespace std;
int main(){long long n;scanf("%lld",&n);long long ans=0;for(long long a=1;a*a<=n;a++)ans+=n/a-a+1;printf("%lld\n",ans);return 0;}
