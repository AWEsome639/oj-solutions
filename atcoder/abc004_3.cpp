#include <cstdio>
int main(){long long n;scanf("%lld",&n);int c[6]={1,2,3,4,5,6};int k=(int)(n%30);for(int i=0;i<k;i++){int a=i%5,b=a+1;int t=c[a];c[a]=c[b];c[b]=t;}for(int i=0;i<6;i++)printf("%d",c[i]);printf("\n");return 0;}
