#include <cstdio>
int main(){
  int N,K; scanf("%d %d",&N,&K);
  int A[105];
  for(int i=0;i<N;i++) scanf("%d",&A[i]);
  int ans=0;
  for(int i=0;i<N;i++) if(A[i]==K) ans++;
  for(int i=0;i+1<N;i++){
    int lo=A[i]<A[i+1]?A[i]:A[i+1];
    int hi=A[i]<A[i+1]?A[i+1]:A[i];
    if(K>lo&&K<hi) ans++;
  }
  printf("%d\n",ans);
  return 0;
}
