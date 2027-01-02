#include <bits/stdc++.h>
using namespace std;
int main(){int n;scanf("%d",&n);vector<long long>a(n);vector<long long>b;
for(auto&v:a){scanf("%lld",&v);b.push_back(v);}
sort(b.begin(),b.end());b.erase(unique(b.begin(),b.end()),b.end());
for(int i=0;i<n;i++){if(i)printf(" ");printf("%ld",(long)(lower_bound(b.begin(),b.end(),a[i])-b.begin()+1));}
printf("\n");}
