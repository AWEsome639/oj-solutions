#include <bits/stdc++.h>
using namespace std;
int main(){int n;scanf("%d",&n);vector<long long>B(n),R(n);
for(auto&v:B)scanf("%lld",&v);for(auto&v:R)scanf("%lld",&v);
double sb=0,sr=0;for(auto v:B)sb+=v;for(auto v:R)sr+=v;
printf("%.12f\n",sb/n+sr/n);}
