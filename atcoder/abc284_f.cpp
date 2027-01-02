#include <cstdio>
#include <vector>
#include <cstring>
#include <algorithm>
using namespace std;
static char T[2000006], R[2000006], Y1[4000010], Y2[4000010];
static int z1[4000010], z2[4000010];
void zfun(const char* s,int n,int* z){
  z[0]=n; int l=0,r=0;
  for(int i=1;i<n;i++){
    int k=0; if(i<r) k=min(r-i,z[i-l]);
    while(i+k<n && s[k]==s[i+k]) k++;
    z[i]=k; if(i+k>r){l=i;r=i+k;}
  }
}
int main(){
  int N; if(scanf("%d %s",&N,T)!=2) return 0;
  for(int i=0;i<N;i++) R[i]=T[2*N-1-i];
  // Y1 = R # T ; Y2 = T # R
  memcpy(Y1,R,N); Y1[N]='#'; memcpy(Y1+N+1,T,2*N);
  memcpy(Y2,T,2*N); Y2[2*N]='#'; memcpy(Y2+2*N+1,R,N);
  int L1=2*N+1, L2=3*N+1;
  zfun(Y1,L1,z1); zfun(Y2,L2,z2);
  int ai=-1;
  for(int i=0;i<=N;i++){
    // A: T[0..i) == R[N-i..N)  -> z2 at pos 2N+1+(N-i) >= i
    bool ok=true;
    if(i>0){ int p=2*N+1+(N-i); if(z2[p]<i) ok=false; }
    // B: LCP(R,T[i..)) >= N-i -> z1 at pos N+1+i
    if(ok && i<N){ int p=N+1+i; if(z1[p]<N-i) ok=false; }
    if(ok){ ai=i; break; }
  }
  if(ai<0){ puts("-1"); return 0; }
  for(int k=0;k<N;k++) putchar(T[ai+N-1-k]);
  printf("\n%d\n",ai);
  return 0;
}
