#include <bits/stdc++.h>
using namespace std;
static inline int rd(){ int c=getchar(); while(c<'0'||c>'9') c=getchar(); int x=0; while(c>='0'&&c<='9'){ x=x*10+(c-'0'); c=getchar(); } return x; }
int main(){
  int H=rd(), W=rd();
  vector<int> A((size_t)H*W);
  vector<long long> rs(H,0), cs(W,0);
  for(int i=0;i<H;i++) for(int j=0;j<W;j++){ int v=rd(); A[(size_t)i*W+j]=v; rs[i]+=v; cs[j]+=v; }
  string out; out.reserve((size_t)H*W*7);
  char buf[24];
  for(int i=0;i<H;i++){
    for(int j=0;j<W;j++){
      long long v=rs[i]+cs[j]-A[(size_t)i*W+j];
      int n=snprintf(buf,sizeof(buf),"%lld",v);
      out.append(buf,n);
      out.push_back(j==W-1?'\n':' ');
    }
  }
  fwrite(out.data(),1,out.size(),stdout);
  return 0;
}
