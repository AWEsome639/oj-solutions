
#include <bits/stdc++.h>
using namespace std;
int main(){int N;if(scanf("%d",&N)!=1)return 0;long long x=0;for(int i=0;i<N;i++){long long a;scanf("%lld",&a);x^=a;}
printf("%s\n",x?"First":"Second");return 0;}
