#include <cstdio>
#include <algorithm>
using namespace std;
int N, A[22][22], S[22][22], D[22][22];
int main(){
  if(scanf("%d",&N)!=1) return 0;
  for(int i=0;i<N;i++) for(int j=0;j<N;j++) scanf("%d",&A[i][j]);
  for(int i=0;i<N;i++) for(int j=0;j<N;j++) scanf("%d",&S[i][j]);
  int cnt=0;
  for(int v=0; v<=100; v++){
    for(int i=0;i<N;i++) for(int j=0;j<N;j++) D[i][j] = (A[i][j]==-1? v : A[i][j]);
    for(int k=0;k<N;k++) for(int i=0;i<N;i++) for(int j=0;j<N;j++)
      if(D[i][k]+D[k][j] < D[i][j]) D[i][j] = D[i][k]+D[k][j];
    bool ok=true;
    for(int i=0;i<N && ok;i++) for(int j=0;j<N;j++) if(D[i][j]!=S[i][j]){ ok=false; break; }
    if(ok) cnt++;
  }
  printf("%d\n", cnt);
  return 0;
}
