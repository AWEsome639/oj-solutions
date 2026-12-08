// UOJ 709 末日魔法少女计划  -- self-verifying constructive solution
#include <bits/stdc++.h>
using namespace std;
int n,k;
// candidates: list of (len, alignment) level specs, plus "all len<=K" prefix
struct Cand{ int Kfine; vector<pair<int,int>> lv; }; // lv: (length, align)
int main(){
  if(scanf("%d %d",&n,&k)!=2) return 0;
  vector<Cand> cands;
  // c0: pure dyadic 2^p aligned 2^p
  { Cand c; c.Kfine=0; for(int p=1;p<=11;p++){int L=1<<p; if(L>n)break; c.lv.push_back({L,L});} cands.push_back(c); }
  // c1: all len<=2 + dyadic 4,8,16...
  { Cand c; c.Kfine=2; for(int p=2;p<=11;p++){int L=1<<p; if(L>n)break; c.lv.push_back({L,L});} cands.push_back(c); }
  // c2: all len<=4
  { Cand c; c.Kfine=4; for(int p=3;p<=11;p++){int L=1<<p; if(L>n)break; c.lv.push_back({L,L});} cands.push_back(c); }
  // c3: all len<=8
  { Cand c; c.Kfine=8; for(int p=4;p<=11;p++){int L=1<<p; if(L>n)break; c.lv.push_back({L,L});} cands.push_back(c); }

  vector<pair<int,int>> best; vector<pair<int,int>> eg;
  for(size_t q=0;q<cands.size();q++){
    eg.clear();
    for(int t=2;t<=cands[q].Kfine;t++) for(int i=0;i+t<=n;i++) eg.push_back({i,i+t});
    for(auto&lv:cands[q].lv){ int L=lv.first,A=lv.second; for(int i=0;i+L<=n;i+=A) eg.push_back({i,i+L}); }
    // dedup
    sort(eg.begin(),eg.end()); eg.erase(unique(eg.begin(),eg.end()),eg.end());
    // diameter check (must be <= k)
    static vector<vector<int>> out; out.assign(n+2,{});
    for(size_t t=0;t<eg.size();t++) out[eg[t].first].push_back(eg[t].second);
    const int INF=1e9; vector<int> d(n+1); int mx=0; bool ok=true;
    for(int s=0;s<=n&&ok;s++){
      for(int v=s;v<=n;v++) d[v]=INF; d[s]=0;
      for(int v=s;v<=n;v++) if(d[v]<INF){
        if(v+1<=n && d[v]+1<d[v+1]) d[v+1]=d[v]+1;
        for(size_t t2=0;t2<out[v].size();t2++){int u=out[v][t2]; if(d[v]+1<d[u]) d[u]=d[v]+1;}
      }
      for(int v=s;v<=n;v++){ if(d[v]>mx) mx=d[v]; if(mx>k){ok=false;break;} }
    }
    if(ok && (best.empty()||eg.size()<best.size())) best=eg;
  }
  if(best.empty()){ // provably-safe fallback: all len<=ceil(n/k)
    int L=(n+k-1)/k; if(L<2)L=2;
    for(int t=2;t<=L;t++) for(int i=0;i+t<=n;i++) best.push_back({i,i+t});
  }
  printf("%d\n",(int)best.size());
  for(size_t t=0;t<best.size();t++) printf("%d %d\n",best[t].first,best[t].second);
  return 0;
}
