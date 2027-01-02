#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);

int N,K;cin>>N>>K;string s;cin>>s;vector<int> e(N+2,0);int cur=0,ans=0;
for(int i=0;i<N;i++){cur^=e[i];int bit=(s[i]-'0')^cur;
 if(bit==0){if(i+K>N){cout<<-1<<"\n";return 0;}ans++;cur^=1;e[i+K]^=1;}}
cout<<ans<<"\n";return 0;}
