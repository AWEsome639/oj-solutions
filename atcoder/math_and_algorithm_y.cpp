#include <bits/stdc++.h>
using namespace std;
int main(){int n;scanf("%d",&n);vector<long long>A(n),B(n);
for(auto&v:A)scanf("%lld",&v);for(auto&v:B)scanf("%lld",&v);
double s=0;for(int i=0;i<n;i++)s+=(double)A[i]/3.0+(double)B[i]*2.0/3.0;
printf("%.12f\n",s);}
