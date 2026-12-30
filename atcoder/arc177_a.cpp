#include <cstdio>
int main(){
  long long cnt[6]; long long val[6]={1,5,10,50,100,500};
  // input order: A B C D E F = 1,5,10,50,100,500
  for(int i=0;i<6;i++) scanf("%lld",&cnt[i]);
  int N; scanf("%d",&N);
  for(int i=0;i<N;i++){
    long long X; scanf("%lld",&X);
    for(int k=5;k>=0;k--){
      long long use = X/val[k]; if(use>cnt[k]) use=cnt[k];
      X -= use*val[k]; cnt[k]-=use;
    }
    if(X>0){ printf("No\n"); return 0; }
  }
  printf("Yes\n");
  return 0;
}
