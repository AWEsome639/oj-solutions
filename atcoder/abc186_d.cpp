#include <cstdio>
#include <algorithm>
using namespace std;
long long a[200005];
int main(){
    int n; if(scanf("%d",&n)!=1) return 0;
    for(int i=0;i<n;i++) scanf("%lld",&a[i]);
    sort(a,a+n);
    long long ans=0, pre=0;
    for(int i=0;i<n;i++){ ans += a[i]*(long long)i - pre; pre += a[i]; }
    printf("%lld\n", ans);
    return 0;
}
