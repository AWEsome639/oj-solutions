#include <cstdio>
#include <algorithm>
using namespace std;
int d[200005],t[200005];
int main(){int n,m;if(scanf("%d",&n)!=1)return 0;for(int i=0;i<n;i++)scanf("%d",&d[i]);if(scanf("%d",&m)!=1)return 0;for(int i=0;i<m;i++)scanf("%d",&t[i]);sort(d,d+n);sort(t,t+m);int i=0,j=0;bool ok=true;while(j<m&&i<n){if(d[i]==t[j]){i++;j++;}else if(d[i]<t[j])i++;else{ok=false;break;}}if(j<m)ok=false;printf(ok?"YES\n":"NO\n");return 0;}
