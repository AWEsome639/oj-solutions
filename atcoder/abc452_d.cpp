#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){string S,T;if(!(cin>>S))return 0;cin>>T;int N=S.size(),K=T.size();
 vector<array<int,26>> nxt(N+1);
 for(int c=0;c<26;c++)nxt[N][c]=N;
 for(int i=N-1;i>=0;i--){nxt[i]=nxt[i+1];nxt[i][S[i]-'a']=i;}
 ll ans=0;
 for(int l=0;l<N;l++){int pos=l;bool ok=true;for(int j=0;j<K;j++){int c=T[j]-'a';if(pos>N){ok=false;break;}int id=nxt[pos][c];if(id==N){ok=false;break;}pos=id+1;}if(!ok)ans+=(ll)(N-l);else ans+=(ll)(pos-l-1);}
 printf("%lld\n",ans);return 0;}
