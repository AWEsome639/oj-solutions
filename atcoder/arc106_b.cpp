#include <cstdio>
#include <vector>
using namespace std;
int f[200005];
int find(int x){while(f[x]!=x){f[x]=f[f[x]];x=f[x];}return x;}
int main(){
    int n,m;
    if(scanf("%d %d",&n,&m)!=2) return 0;
    vector<long long> a(n+1),b(n+1);
    for(int i=1;i<=n;i++) scanf("%lld",&a[i]);
    for(int i=1;i<=n;i++) scanf("%lld",&b[i]);
    for(int i=1;i<=n;i++) f[i]=i;
    for(int i=0;i<m;i++){int c,d;scanf("%d %d",&c,&d);int rc=find(c),rd=find(d);if(rc!=rd) f[rc]=rd;}
    vector<long long> da(n+1,0),db(n+1,0);
    for(int i=1;i<=n;i++){int r=find(i);da[r]+=a[i];db[r]+=b[i];}
    for(int i=1;i<=n;i++) if(da[i]!=db[i]){printf("No\n");return 0;}
    printf("Yes\n");
    return 0;
}
