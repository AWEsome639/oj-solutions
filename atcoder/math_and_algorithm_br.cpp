#include <bits/stdc++.h>
int main(){int N,X;if(scanf("%d %d",&N,&X)!=2)return 0;long long cnt=0;
for(int a=1;a<=N;a++)for(int b=a+1;b<=N;b++)for(int c=b+1;c<=N;c++)if(a+b+c==X)cnt++;
printf("%lld\n",cnt);return 0;}
