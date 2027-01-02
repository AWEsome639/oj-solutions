#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);

int N,M;cin>>N>>M;vector<int> cnt(M+1,0);
for(int i=0;i<N;i++){int K;cin>>K;for(int j=0;j<K;j++){int c;cin>>c;cnt[c]++;}}
int ans=0;for(int i=1;i<=M;i++)if(cnt[i]==N)ans++;cout<<ans<<"\n";return 0;}
