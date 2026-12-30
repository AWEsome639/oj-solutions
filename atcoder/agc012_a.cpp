#include <cstdio>
#include <algorithm>
#include <functional>
using namespace std;
long long a[300005];
int main(){
    int n; if(scanf("%d",&n)!=1) return 0;
    for(int i=0;i<3*n;i++) scanf("%lld",&a[i]);
    sort(a,a+3*n,greater<long long>());
    long long ans=0;
    for(int i=0;i<n;i++) ans += a[2*i+1];
    printf("%lld\n", ans);
    return 0;
}
