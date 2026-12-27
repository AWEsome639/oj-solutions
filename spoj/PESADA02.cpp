#include <stdio.h>
int first[2000001];
int main(){int i,n,x,t;for(i=0;i<=2000000;i++)first[i]=-1;scanf("%d",&n);for(i=0;i<n;i++){scanf("%d",&x);int k=x+1000000;if(k>=0&&k<=2000000&&first[k]==-1)first[k]=i;}scanf("%d",&t);while(t--){scanf("%d",&x);int k=x+1000000;printf("%d\n",(k>=0&&k<=2000000)?first[k]:-1);}return 0;}
