#include <bits/stdc++.h>
using namespace std;
int main(){int n;long long k;scanf("%d %lld",&n,&k);vector<long long>A(n),B(n),C(n),D(n);
for(auto&v:A)scanf("%lld",&v);for(auto&v:B)scanf("%lld",&v);
for(auto&v:C)scanf("%lld",&v);for(auto&v:D)scanf("%lld",&v);
vector<long long> s1,s2;s1.reserve((size_t)n*n);s2.reserve((size_t)n*n);
for(int i=0;i<n;i++)for(int j=0;j<n;j++){s1.push_back(A[i]+B[j]);s2.push_back(C[i]+D[j]);}
sort(s2.begin(),s2.end());
for(auto&v:s1){if(binary_search(s2.begin(),s2.end(),k-v)){printf("Yes\n");return 0;}}
printf("No\n");return 0;}
