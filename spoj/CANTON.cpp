#include <bits/stdc++.h>
using namespace std;
int main(){int t;scanf("%d",&t);while(t--){long long n;scanf("%lld",&n);long long d=1;while(d*(d+1)/2<n)d++;long long k=n-(d-1)*d/2;long long a,b;if(d%2==0){a=k;b=d-k+1;}else{a=d-k+1;b=k;}printf("TERM %lld IS %lld/%lld\n",n,a,b);}return 0;}
