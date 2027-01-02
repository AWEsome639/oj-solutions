#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);

int H,W;cin>>H>>W;vector<string> g(H);for(auto&s:g)cin>>s;vector<pair<int,int>> v;
for(int i=0;i<H;i++)for(int j=0;j<W;j++)if(g[i][j]=='T')v.push_back({i+1,j+1});
cout<<v.size()<<"\n";for(auto&p:v)cout<<p.first<<" "<<p.second<<"\n";return 0;}
