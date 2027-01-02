#include <bits/stdc++.h>
using namespace std;
int main(){int N;if(scanf("%d",&N)!=1)return 0;vector<long long>a(N+1);for(int i=1;i<=N;i++)scanf("%lld",&a[i]);int best=-1;long long bv=-1;for(int i=2;i<=N;i++)if(a[i]>bv){bv=a[i];best=i;}if(best!=-1&&bv>a[1])printf("%d\n",best);else printf("-1\n");return 0;}