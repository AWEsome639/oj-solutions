#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N; if(!(cin>>N)) return 0;
 long long mx=-1; vector<int> ans;
 for(int i=1;i<=N;i++){ long long h; cin>>h; if(h>mx){ mx=h; ans.push_back(i); } }
 for(size_t i=0;i<ans.size();i++){ if(i) cout<<" "; cout<<ans[i]; } cout<<"\n";
 return 0;}
