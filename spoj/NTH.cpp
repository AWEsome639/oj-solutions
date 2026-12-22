#include <bits/stdc++.h>
using namespace std;
int main(){int P;if(scanf("%d",&P)!=1)return 0;while(P--){int k;scanf("%d",&k);long long a[10];for(int i=0;i<10;i++)scanf("%lld",&a[i]);sort(a,a+10,greater<long long>());printf("%d %lld\n",k,a[2]);}return 0;}
