#include <cstdio>
#include <algorithm>
using namespace std;
long long a[100005];
int main(){int n;if(scanf("%d",&n)!=1)return 0;for(int i=0;i<n;i++)scanf("%lld",&a[i]);sort(a,a+n);int distinct=1;for(int i=1;i<n;i++)if(a[i]!=a[i-1])distinct++;bool ok=false;if(distinct==1){ok=(a[0]==0);}else if(n%3==0){if(distinct==2){long long c0=0;for(int i=0;i<n;i++)if(a[i]==a[0])c0++;ok=(a[0]==0&&c0==n/3);}else if(distinct==3){long long v[3];int c[3]={0,0,0};int k=0;for(int i=0;i<n;i++){if(i==0||a[i]!=a[i-1]){v[k]=a[i];k++;}c[k-1]++;}if(c[0]==n/3&&c[1]==n/3&&c[2]==n/3&&(v[0]^v[1]^v[2])==0)ok=true;}}printf(ok?"Yes\n":"No\n");return 0;}
