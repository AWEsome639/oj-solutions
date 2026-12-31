#include <cstdio>
int p[100005];
int find(int x){
  while(p[x]!=x){ p[x]=p[p[x]]; x=p[x]; }
  return x;
}
int main(){
  int N,M;
  if(scanf("%d %d",&N,&M)!=2) return 0;
  for(int i=1;i<=N;i++) p[i]=i;
  int deg[100005];
  for(int i=0;i<100005;i++) deg[i]=0;
  bool ok=true;
  for(int i=0;i<M;i++){
    int a,b; scanf("%d %d",&a,&b);
    deg[a]++; deg[b]++;
    if(deg[a]>2||deg[b]>2) ok=false;
    int ra=find(a), rb=find(b);
    if(ra==rb) ok=false;
    else p[ra]=rb;
  }
  printf("%s\n", ok?"Yes":"No");
  return 0;
}
