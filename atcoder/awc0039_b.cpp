#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N,M,T; if(!(cin>>N>>M>>T)) return 0;
 vector<long long> sum(N,0), cnt(N,0);
 for(int i=0;i<M;i++){ int c; long long s; cin>>c>>s; --c; sum[c]+=s; cnt[c]++; }
 int ans=0;
 for(int i=0;i<N;i++) if(cnt[i]>0 && sum[i] < (long long)T*cnt[i]) ans++;
 cout<<ans<<"\n"; return 0;}
