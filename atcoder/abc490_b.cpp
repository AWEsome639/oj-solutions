#include <cstdio>
int main(){
  int N; scanf("%d",&N);
  int A[105],B[105];
  for(int i=0;i<N;i++) scanf("%d",&A[i]);
  for(int i=0;i<N;i++) scanf("%d",&B[i]);
  int best=0;
  for(int sh=0;sh<N;sh++){
    int c=0;
    for(int i=0;i<N;i++) if(A[i]==B[(i+sh)%N]) c++;
    if(c>best) best=c;
  }
  printf("%d\n",best);
  return 0;
}
