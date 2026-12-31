#include <cstdio>
int main(){int N;if(scanf("%d",&N)!=1)return 0;
int need=N-1;int cnt=0;int first=1;
for(int v=2;v<=10000&&cnt<need;v+=2){
  if(v%3==0||v%5==0||v%7==0){printf(first?"%d":" %d",v);first=0;cnt++;}
}
printf(" 105\n");return 0;}