#include <cstdio>
#include <vector>
using namespace std;
int main(){
  int T;
  if(scanf("%d",&T)!=1) return 0;
  while(T--){
    int n=0,m=0;
    if(scanf("%d %d",&n,&m)!=2) return 0;
    vector<int> w(n);
    for(int i=0;i<n;i++) scanf("%d",&w[i]);
    vector<int> head(n,-1), nxt(2*m>0?2*m:1, -1), to(2*m>0?2*m:1, 0);
    vector<int> indeg(n,0);
    int ec=0;
    for(int i=0;i<m;i++){
      int u=0,v=0;
      if(scanf("%d %d",&u,&v)!=2) return 0;
      --u;--v;
      to[ec]=v; nxt[ec]=head[u]; head[u]=ec; ec++;
      indeg[v]++;
    }
    int W=(n+63)/64;
    vector<unsigned long long> reach((size_t)n*W, 0ULL);
    vector<int> order; order.reserve(n);
    {
      vector<int> stk;
      for(int i=0;i<n;i++) if(indeg[i]==0) stk.push_back(i);
      while(!stk.empty()){
        int u=stk.back(); stk.pop_back();
        order.push_back(u);
        for(int e=head[u]; e!=-1; e=nxt[e]){ int v=to[e]; if(--indeg[v]==0) stk.push_back(v); }
      }
    }
    for(int oi=(int)order.size()-1; oi>=0; oi--){
      int v=order[oi];
      unsigned long long* rv=&reach[(size_t)v*W];
      rv[v>>6] |= 1ULL<<(v&63);
      for(int e=head[v]; e!=-1; e=nxt[e]){
        unsigned long long* ru=&reach[(size_t)to[e]*W];
        for(int i=0;i<W;i++) rv[i] |= ru[i];
      }
    }
    vector<unsigned long long> plane((size_t)10*W, 0ULL);
    for(int i=0;i<n;i++){
      int x=w[i];
      for(int b=0;b<10;b++) if((x>>b)&1) plane[(size_t)b*W+(i>>6)] |= 1ULL<<(i&63);
    }
    for(int v=0;v<n;v++){
      unsigned long long* rv=&reach[(size_t)v*W];
      long long s=0;
      for(int b=0;b<10;b++){
        unsigned long long* pb=&plane[(size_t)b*W];
        long long c=0;
        for(int i=0;i<W;i++) c += __builtin_popcountll(rv[i]&pb[i]);
        s += c<<b;
      }
      printf("%lld%c", s, v+1==n?'\n':' ');
    }
  }
  return 0;
}
