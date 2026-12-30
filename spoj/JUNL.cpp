#include <cstdio>
#include <map>
#include <vector>
#include <algorithm>
#include <string>
using namespace std;
int main(){
  int T; if(scanf("%d",&T)!=1) return 0;
  while(T--){
    int n; scanf("%d",&n);
    map<int,int> h;  // column -> height
    for(int i=0;i<n;i++){
      int x; scanf("%d",&x);
      int L = h.count(x)?h[x]:0;
      while(true){
        if(L==0){ h[x]=1; break; }
        int hr = h.count(x+1)?h[x+1]:0;
        int hl = h.count(x-1)?h[x-1]:0;
        bool right = hr>=L, left = hl>=L;
        if(right && left){ h[x]=L+1; break; }
        if(!right){ x=x+1; L=hr; continue; }
        x=x-1; L=hl; continue;
      }
    }
    int lo=1e9, hi=-1e9, maxh=0;
    for(map<int,int>::iterator it=h.begin(); it!=h.end(); ++it){
      if(it->second>0){ lo=min(lo,it->first); hi=max(hi,it->first); maxh=max(maxh,it->second); }
    }
    for(int lev=maxh-1; lev>=0; --lev){
      string s;
      for(int x=lo;x<=hi;x++){
        int hh = h.count(x)?h[x]:0;
        s += (hh>lev)?'O':'-';
      }
      printf("%s\n", s.c_str());
    }
  }
  return 0;
}
