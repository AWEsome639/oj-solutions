#include <cstdio>
int main(){
  int N,K; if(scanf("%d %d",&N,&K)!=2) return 0;
  if(N==1){ for(int i=0;i<K;i++) printf("1%c", i==K-1?'\n':' '); return 0; }
  int cnt[505]; for(int v=1;v<=N;v++) cnt[v]=K;
  int buf[250005]; int m=0;
  if(N%2==0){
    int f=N/2; buf[m++]=f; cnt[f]--;
  } else {
    int mid=(N+1)/2; for(int i=0;i<K;i++){ buf[m++]=mid; } cnt[mid]=0;
    int nx=(N-1)/2; buf[m++]=nx; cnt[nx]--;
  }
  for(int v=N;v>=1;v--) for(int i=0;i<cnt[v];i++) buf[m++]=v;
  for(int i=0;i<m;i++) printf("%d%c", buf[i], i==m-1?'\n':' ');
  return 0;
}
