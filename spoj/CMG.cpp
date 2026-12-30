#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
int main(){
  int T; if(scanf("%d",&T)!=1) return 0;
  char line[64];
  for(int tc=1;tc<=T;tc++){
    int N; scanf("%d",&N);
    vector<long long> st, mx;
    printf("Case %d:\n", tc);
    for(int i=0;i<N;i++){
      scanf("%s", line);
      if(line[0]=='A'){
        long long x; scanf("%lld",&x);
        st.push_back(x);
        mx.push_back(mx.empty()? x : max(mx.back(), x));
      } else if(line[0]=='R'){
        if(!st.empty()){ st.pop_back(); mx.pop_back(); }
      } else {
        if(st.empty()) printf("Empty\n");
        else printf("%lld\n", mx.back());
      }
    }
  }
  return 0;
}
