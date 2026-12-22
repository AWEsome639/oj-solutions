#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int n;ll S;vector<ll> a,chosen,best;
static bool dfs(int i,ll sum){if(sum==S){best=chosen;return true;}if(i==n||sum>S)return false;chosen.push_back(a[i]);if(dfs(i+1,sum+a[i]+1))return true;chosen.pop_back();return dfs(i+1,sum);}
int main(){int T;if(scanf("%d",&T)!=1)return 0;while(T--){ll total;int cnt;scanf("%lld %d",&total,&cnt);a.resize(cnt);for(int i=0;i<cnt;i++)scanf("%lld",&a[i]);sort(a.rbegin(),a.rend());n=cnt;S=total-1;chosen.clear();best.clear();if(S<0){puts("-1");continue;}if(dfs(0,0)){for(size_t i=0;i<best.size();i++){if(i)putchar(' ');printf("%lld",best[i]);}printf("\n");}else puts("-1");}return 0;}
