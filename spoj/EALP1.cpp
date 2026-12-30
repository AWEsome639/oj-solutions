#include <cstdio>
#include <vector>
using namespace std;
int main(){
  int T; if(scanf("%d",&T)!=1) return 0;
  for(int tc=1;tc<=T;tc++){
    int N; scanf("%d",&N);
    vector<int> a(N); int xr=0;
    for(int i=0;i<N;i++){ scanf("%d",&a[i]); xr^=a[i]; }
    long long cnt=0;
    for(int i=0;i<N;i++){ int t=xr^a[i]; if(t<a[i]) cnt++; }
    printf("Case %d: %lld\n",tc,cnt);
  }
  return 0;
}
