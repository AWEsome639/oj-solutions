#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int T;if(scanf("%d",&T)!=1)return 0;while(T--){int N;ll K;scanf("%d %lld",&N,&K);vector<ll>a(N);for(int i=0;i<N;i++)scanf("%lld",&a[i]);bool found=binary_search(a.begin(),a.end(),K);puts(found?"YES":"NO");}return 0;}
