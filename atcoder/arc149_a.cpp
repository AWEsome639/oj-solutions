#include <cstdio>
int main(){int N;long long M;scanf("%d %lld",&N,&M);long long cur=0;int bestL=0,bestD=0;for(int L=1;L<=N;L++){cur=(cur*10+1)%M;for(int d=9;d>=1;d--){if((long long)d*cur%M==0){bestL=L;bestD=d;break;}}}if(!bestL){printf("-1\n");return 0;}for(int i=0;i<bestL;i++)putchar('0'+bestD);putchar('\n');return 0;}
