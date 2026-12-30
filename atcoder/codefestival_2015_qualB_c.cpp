#include <cstdio>
#include <algorithm>
using namespace std;
int a[100005],b[100005];
bool cmp(int x,int y){return x>y;}
int main(){int n,m;if(scanf("%d %d",&n,&m)!=2)return 0;for(int i=0;i<n;i++)scanf("%d",&a[i]);for(int i=0;i<m;i++)scanf("%d",&b[i]);sort(a,a+n,cmp);sort(b,b+m,cmp);bool ok=(n>=m);for(int i=0;i<m&&ok;i++)if(a[i]<b[i])ok=false;printf(ok?"YES\n":"NO\n");return 0;}
