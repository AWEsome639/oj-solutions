#include <cstdio>
#include <algorithm>
#include <vector>
using namespace std;
int main(){
  int N,M;
  if(scanf("%d %d",&N,&M)!=2) return 0;
  vector<long long> B(N), C(M);
  for(int i=0;i<N;i++) scanf("%lld",&B[i]);
  for(int i=0;i<M;i++) scanf("%lld",&C[i]);
  sort(B.begin(),B.end());
  sort(C.begin(),C.end());
  const long long INF = (long long)4e18;
  vector<long long> prev(M+1,0), cur(M+1,0);
  for(int i=1;i<=N;i++){
    for(int j=0;j<=M;j++){
      if(j<i){ cur[j]=INF; continue; }
      long long best = cur[j-1];
      long long take = prev[j-1] + llabs(B[i-1]-C[j-1]);
      if(take<best) best=take;
      cur[j]=best;
    }
    prev=cur;
  }
  printf("%lld\n", prev[M]);
  return 0;
}
