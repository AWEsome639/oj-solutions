#include <cstdio>
#include <vector>
#include <algorithm>
int main(){
  int N,Q; scanf("%d %d",&N,&Q);
  std::vector<int> v(N);
  for(int i=0;i<N;i++) v[i]=i+1;
  for(int q=0;q<Q;q++){
    int K; scanf("%d",&K);
    std::reverse(v.begin(), v.begin()+K);
    for(int i=0;i<K;i++) v[i]=-v[i];
  }
  for(int i=0;i<N;i++) printf("%d\n",v[i]);
  return 0;
}
