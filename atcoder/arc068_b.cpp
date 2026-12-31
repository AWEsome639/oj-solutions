#include <cstdio>
#include <vector>
int main(){int n;if(scanf("%d",&n)!=1)return 0;
std::vector<int> c(100001,0);
for(int i=0;i<n;i++){int x;scanf("%d",&x);c[x]++;}
int d=0;for(int i=1;i<=100000;i++)if(c[i])d++;
printf("%d\n",(d%2==1)?d:d-1);return 0;}
