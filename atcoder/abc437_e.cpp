#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N;if(scanf("%d",&N)!=1)return 0;
 unordered_map<ll,int> mp; mp.reserve(2*N+16); mp.max_load_factor(0.7f);
 vector<int> trieId(N+1); trieId[0]=0;
 vector<vector<pair<ll,int>>> ch; ch.reserve(N+1); ch.push_back({});
 vector<vector<int>> att; att.reserve(N+1); att.push_back({});
 int nodes=1;
 for(int i=1;i<=N;i++){int x;ll y;scanf("%d %lld",&x,&y);int p=trieId[x];ll key=(ll)p*1000000001LL+y;
   auto it=mp.find(key); int id;
   if(it!=mp.end())id=it->second;
   else {id=nodes++;mp[key]=id;ch.push_back({});att.push_back({});ch[p].push_back({y,id});}
   trieId[i]=id;att[id].push_back(i);
 }
 for(int v=0;v<nodes;v++)if(ch[v].size()>1)sort(ch[v].begin(),ch[v].end());
 vector<int> st;st.reserve(nodes);st.push_back(0);
 string out;out.reserve((size_t)N*8);bool first=true;
 while(!st.empty()){int v=st.back();st.pop_back();
   for(int idx:att[v]){if(!first)out+=' ';out+=to_string(idx);first=false;}
   for(int k=(int)ch[v].size()-1;k>=0;k--)st.push_back(ch[v][k].second);
 }
 out+='\n';fwrite(out.data(),1,out.size(),stdout);return 0;}
