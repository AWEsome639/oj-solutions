#include <cstdio>
int main(){int N,A,B;scanf("%d %d %d",&N,&A,&B);int n=N,t=0;while(1){if(t%2==0){int k=A<n?A:n;n-=k;if(n<=0){printf("Ant\n");return 0;}}else{int k=B<n?B:n;n-=k;if(n<=0){printf("Bug\n");return 0;}}t++;}return 0;}
