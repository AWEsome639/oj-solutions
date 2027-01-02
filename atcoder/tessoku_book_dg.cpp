#include <bits/stdc++.h>
using namespace std;
int main(){int N;long long X,Y;if(scanf("%d %lld %lld",&N,&X,&Y)!=3)return 0;
int g[5]={0,0,1,1,2};long long x=0;
for(int i=0;i<N;i++){long long a;scanf("%lld",&a);x^=g[a%5];}
printf("%s\n",x?"First":"Second");return 0;}
