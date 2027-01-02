#include <bits/stdc++.h>
using namespace std;
int main(){int n,r;scanf("%d %d",&n,&r);long long c=1;
for(int i=1;i<=r;i++){c=c*(n-i+1)/i;}
printf("%lld\n",c);}
