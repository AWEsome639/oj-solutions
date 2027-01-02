#include <bits/stdc++.h>
using namespace std;
int main(){int n,x;scanf("%d %d",&n,&x);vector<int>a(n);
for(auto&v:a)scanf("%d",&v);
printf("%ld\n",(long)(lower_bound(a.begin(),a.end(),x)-a.begin()+1));}
