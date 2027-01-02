#include <bits/stdc++.h>
using namespace std;
static bool diff1(const string&a,const string&b){
  int c=0; for(size_t i=0;i<a.size();i++) if(a[i]!=b[i]){ if(++c>1) return false; }
  return c==1;
}
int main(){ string first,last; if(!(cin>>first)) return 0; cin>>last; int N; cin>>N;
  vector<string> ws(N); for(auto&s:ws) cin>>s;
  if(first==last){ cout<<0<<"\n"<<first<<"\n"<<last<<"\n"; return 0; }
  vector<string> nodes; map<string,int> idx;
  auto get=[&](const string&s){ auto it=idx.find(s); if(it!=idx.end()) return it->second;
    int id=(int)nodes.size(); idx[s]=id; nodes.push_back(s); return id; };
  get(first); for(auto&s:ws) get(s); int li=get(last);
  int n=(int)nodes.size();
  vector<int> prev(n,-1); vector<char> vis(n,0);
  queue<int> q; int st=idx[first]; vis[st]=1; q.push(st);
  while(!q.empty()){ int u=q.front(); q.pop();
    for(int v=0;v<n;v++) if(!vis[v] && nodes[u].size()==nodes[v].size() && diff1(nodes[u],nodes[v])){
      vis[v]=1; prev[v]=u; q.push(v);
    }
  }
  if(!vis[li]){ cout<<-1<<endl; return 0; }
  vector<int> path; for(int x=li;x!=-1;x=prev[x]) path.push_back(x);
  reverse(path.begin(),path.end());
  cout<<(int)path.size()-2<<"\n";
  for(int x: path) cout<<nodes[x]<<"\n";
  return 0; }
