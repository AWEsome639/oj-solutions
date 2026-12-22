#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD=998244353;
int main(){string S;if(!(cin>>S))return 0;int n=S.size();ll ans=0;int lastBad=-1;
 for(int r=0;r<n;r++){if(r>0&&S[r]==S[r-1])lastBad=r-1;ans=(ans+(r-lastBad))%MOD;}
 printf("%lld\n",ans);return 0;}
