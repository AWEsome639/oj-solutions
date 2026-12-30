#include <cstdio>
int main(){int N,M,A,B;scanf("%d %d %d %d",&N,&M,&A,&B);for(int i=1;i<=M;i++){int c;scanf("%d",&c);if(N<=A)N+=B;if(N<c){printf("%d\n",i);return 0;}N-=c;}printf("complete\n");return 0;}
