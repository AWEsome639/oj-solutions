#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int T;if(scanf("%d",&T)!=1)return 0;while(T--){int n;scanf("%d",&n);vector<vector<ll>> a(n,vector<ll>(n,0));for(int i=0;i<n;i++)for(int j=0;j<=i;j++)scanf("%lld",&a[i][j]);for(int i=n-2;i>=0;i--)for(int j=0;j<=i;j++)a[i][j]+=max(a[i+1][j],a[i+1][j+1]);printf("%lld\n",a[0][0]);}return 0;}
