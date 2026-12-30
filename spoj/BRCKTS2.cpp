#include <cstdio>
#include <vector>
#include <cstring>
using namespace std;
char s[400005];
int main(){
  int T; if(scanf("%d",&T)!=1) return 0;
  while(T--){
    if(scanf("%s",s)!=1) return 0;
    vector<long long> sw, sh;
    vector<int> sc;
    long long ans=0;
    int L=strlen(s);
    for(int i=0;i<L;i++){
      if(s[i]=='('){ sw.push_back(0); sh.push_back(0); sc.push_back(0); }
      else {
        long long w,h; int k=sc.back();
        if(k==0){ w=1; h=1; }
        else { w = sw.back() + (k-1) + 2; h = sh.back() + 1; }
        sw.pop_back(); sh.pop_back(); sc.pop_back();
        int depth = (int)sw.size();  // 0-based: root-level groups depth 0
        if(depth % 2 == 0) ans += w*h; else ans -= w*h;
        if(!sw.empty()){
          sw.back() += w;
          if(h > sh.back()) sh.back() = h;
          sc.back()++;
        }
      }
    }
    printf("%lld\n",ans);
  }
  return 0;
}
