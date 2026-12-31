#include <bits/stdc++.h>
using namespace std;
int main(){long long N;scanf("%lld",&N);
long long ans=0;
for(long long q=1;q*(q+1)<N;q++)if(N%q==0)ans+=N/q-1;
printf("%lld\n",ans);return 0;}
