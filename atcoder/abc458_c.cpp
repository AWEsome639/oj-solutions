#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){string S;if(!(cin>>S))return 0;int n=S.size();ll ans=0;for(int i=0;i<n;i++)if(S[i]=='C')ans+=min(i,n-1-i)+1;printf("%lld\n",ans);return 0;}
