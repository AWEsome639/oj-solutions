#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD=998244353;
int main(){string S;if(!(cin>>S))return 0;ll dp[3]={0,0,0};ll total=0;
 for(size_t i=0;i<S.size();i++){int c=S[i]-'a';ll add=(1+total-dp[c])%MOD;if(add<0)add+=MOD;dp[c]=(dp[c]+add)%MOD;total=(total+add)%MOD;}
 printf("%lld\n",total);return 0;}
