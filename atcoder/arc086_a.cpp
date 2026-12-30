#include <cstdio>
#include <algorithm>
#include <functional>
using namespace std;
int cnt[200005];
int main(){
    int n,k; if(scanf("%d %d",&n,&k)!=2) return 0;
    for(int i=0;i<n;i++){ int a; scanf("%d",&a); cnt[a]++; }
    int v[200005], m=0;
    for(int i=1;i<=n;i++) if(cnt[i]>0) v[m++]=cnt[i];
    if(m<=k){ printf("0\n"); return 0; }
    sort(v,v+m,greater<int>());
    int keep=0; for(int i=0;i<k;i++) keep+=v[i];
    printf("%d\n", n-keep);
    return 0;
}
