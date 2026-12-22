#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct Frame{int v,p,idx;};
int main(){int N;if(scanf("%d",&N)!=1)return 0;vector<ll>A(N+1);vector<ll> vals;vals.reserve(N);for(int i=1;i<=N;i++){scanf("%lld",&A[i]);vals.push_back(A[i]);}
 sort(vals.begin(),vals.end());vals.erase(unique(vals.begin(),vals.end()),vals.end());
 vector<int> id(N+1);for(int i=1;i<=N;i++)id[i]=lower_bound(vals.begin(),vals.end(),A[i])-vals.begin();
 vector<vector<int>> adj(N+1);for(int i=0;i<N-1;i++){int u,v;scanf("%d %d",&u,&v);adj[u].push_back(v);adj[v].push_back(u);}
 vector<int> cnt(vals.size(),0);int dup=0;vector<unsigned char> ans(N+1,0);
 vector<Frame> st;st.reserve(N);st.push_back({1,0,0});
 cnt[id[1]]++;if(cnt[id[1]]>=2)dup++;ans[1]=(dup>0);
 while(!st.empty()){
  int v=st.back().v;int p=st.back().p;
  if(st.back().idx<(int)adj[v].size()){
   int to=adj[v][st.back().idx++];
   if(to==p)continue;
   cnt[id[to]]++;if(cnt[id[to]]>=2)dup++;
   ans[to]=(dup>0);
   st.push_back({to,v,0});
  }else{
   if(cnt[id[v]]>=2)dup--;
   cnt[id[v]]--;
   st.pop_back();
  }
 }
 string out;out.reserve(N*4);for(int i=1;i<=N;i++)out+=ans[i]?"Yes\n":"No\n";fwrite(out.data(),1,out.size(),stdout);return 0;}
