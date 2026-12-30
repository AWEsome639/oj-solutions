#include <cstdio>
#include <unordered_set>
using namespace std;
int main(){
  int T; if(scanf("%d",&T)!=1) return 0;
  int dx[8]={2,2,1,1,-2,-2,-1,-1}, dy[8]={1,-1,2,-2,1,-1,2,-2};
  while(T--){
    int n; scanf("%d",&n);
    unordered_set<long long> s; s.reserve(n*2+8);
    int x,y;
    for(int i=0;i<n;i++){ scanf("%d %d",&x,&y); s.insert((long long)x*1000+y); }
    int ans=0;
    for(auto v : s){
      int r=(int)(v/1000), c=(int)(v%1000), d=0;
      for(int k=0;k<8;k++){
        int nr=r+dx[k], nc=c+dy[k];
        if(s.count((long long)nr*1000+nc)) d++;
      }
      if(d>ans) ans=d;
    }
    printf("%d\n",ans);
  }
  return 0;
}
