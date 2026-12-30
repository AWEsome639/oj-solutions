#include <cstdio>
#include <vector>
#include <unordered_set>
int main(){
  long long H,W; int C,Q;
  scanf("%lld %lld %d %d",&H,&W,&C,&Q);
  std::vector<int> t(Q), nn(Q), c(Q);
  for(int i=0;i<Q;i++) scanf("%d %d %d",&t[i],&nn[i],&c[i]);
  std::unordered_set<long long> rows, cols;
  rows.reserve(1024); cols.reserve(1024);
  std::vector<long long> cnt(C+1,0);
  long long usedR=0, usedC=0;
  for(int i=Q-1;i>=0;i--){
    if(t[i]==1){
      if(rows.count(nn[i])) continue;
      rows.insert(nn[i]); usedR++;
      cnt[c[i]] += W-usedC;
    } else {
      if(cols.count(nn[i])) continue;
      cols.insert(nn[i]); usedC++;
      cnt[c[i]] += H-usedR;
    }
  }
  for(int i=1;i<=C;i++) printf("%lld%c",cnt[i], i==C?'\n':' ');
}
