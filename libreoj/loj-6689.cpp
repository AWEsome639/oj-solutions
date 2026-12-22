#include <bits/stdc++.h>
using namespace std;
int main(){int n;if(scanf("%d",&n)!=1)return 0;long long x=0;for(int i=0;i<n;i++){long long a;scanf("%lld",&a);x^=a;}printf("%lld\n",x);return 0;}
