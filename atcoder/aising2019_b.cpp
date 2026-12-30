#include <cstdio>
int main(){int n,A,B;scanf("%d %d %d",&n,&A,&B);int c1=0,c2=0,c3=0;
for(int i=0;i<n;i++){int p;scanf("%d",&p);if(p<=A)c1++;else if(p<=B)c2++;else c3++;}
int m=c1<c2?c1:c2;if(c3<m)m=c3;printf("%d\n",m);}
