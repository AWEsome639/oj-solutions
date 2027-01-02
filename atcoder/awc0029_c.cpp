#include <bits/stdc++.h>
using namespace std;
int main(){int N;if(scanf("%d",&N)!=1)return 0;long long a=-1,b=-1;for(int i=0;i<N;i++){long long x;scanf("%lld",&x);if(x>a){b=a;a=x;}else if(x>b)b=x;}printf("%lld\n",a+b);return 0;}