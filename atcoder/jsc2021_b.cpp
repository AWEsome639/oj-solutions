#include <cstdio>
int main(){int n,m,a[1024],b[1024],cnt[2048]={0};scanf("%d %d",&n,&m);
for(int i=0;i<n;i++){scanf("%d",&a[i]);cnt[a[i]]++;}
for(int i=0;i<m;i++){scanf("%d",&b[i]);cnt[b[i]]++;}
int first=1;for(int v=1;v<2048;v++)if(cnt[v]==1){if(!first)printf(" ");printf("%d",v);first=0;}
printf("\n");}
