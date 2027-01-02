#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N,M;cin>>N>>M;vector<long long>W(M-1);for(auto&x:W)cin>>x;
vector<long long>val;vector<int>pos;long long mx=-1;
for(int i=0;i<M-1;i++){if(W[i]>mx){mx=W[i];val.push_back(W[i]);pos.push_back(i+1);}}
for(int j=0;j<N;j++){long long B;cin>>B;
 auto it=upper_bound(val.begin(),val.end(),B);int ans;
 if(it==val.end())ans=M; else ans=pos[it-val.begin()];
 cout<<ans<<"\n";}
return 0;}
