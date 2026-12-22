#include <bits/stdc++.h>
using namespace std;
int main(){string S,T;if(!(cin>>S>>T))return 0;vector<int> sa,ta;string sn,tn;int cnt=0;
 for(size_t i=0;i<S.size();i++){char c=S[i];if(c=='A')cnt++;else{sa.push_back(cnt);cnt=0;sn+=c;}}sa.push_back(cnt);cnt=0;
 for(size_t i=0;i<T.size();i++){char c=T[i];if(c=='A')cnt++;else{ta.push_back(cnt);cnt=0;tn+=c;}}ta.push_back(cnt);
 if(sn!=tn){printf("-1\n");return 0;}
 long long ans=0;for(size_t i=0;i<sa.size();i++){int d=sa[i]-ta[i];if(d<0)d=-d;ans+=d;}
 printf("%lld\n",ans);return 0;}
