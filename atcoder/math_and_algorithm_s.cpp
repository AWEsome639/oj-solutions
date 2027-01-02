#include <bits/stdc++.h>
using namespace std;
int main(){int n;scanf("%d",&n);long long c[4]={0,0,0,0};
for(int i=0;i<n;i++){int x;scanf("%d",&x);c[x]++;}
long long a=0;for(int k=1;k<=3;k++)a+=c[k]*(c[k]-1)/2;
printf("%lld\n",a);}
