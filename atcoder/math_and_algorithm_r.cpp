#include <bits/stdc++.h>
using namespace std;
int main(){int n;scanf("%d",&n);long long c[5]={0,0,0,0,0};
for(int i=0;i<n;i++){int x;scanf("%d",&x);c[x/100]++;}
printf("%lld\n",c[1]*c[4]+c[2]*c[3]);}
