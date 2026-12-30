#include <cstdio>
#include <vector>
int main(){
  int N; long long D; scanf("%d %lld",&N,&D);
  std::vector<long long> X(N);
  for(int i=0;i<N;i++) scanf("%lld",&X[i]);
  std::vector<int> res;
  for(int i=0;i<N;i++){
    bool ok=true;
    for(int j=0;j<N;j++) if(j!=i){
      long long d=X[i]-X[j]; if(d<0)d=-d;
      if(d<D){ok=false;break;}
    }
    if(ok) res.push_back(i+1);
  }
  printf("%d\n",(int)res.size());
  for(size_t k=0;k<res.size();k++){ printf("%d%c",res[k], k+1==res.size()?'\n':' '); }
  return 0;
}
