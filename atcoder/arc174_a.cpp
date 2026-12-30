#include <cstdio>
#include <algorithm>
using namespace std;
long long a[300005];
int main(){
    int n; long long c;
    if(scanf("%d %lld",&n,&c)!=2) return 0;
    long long total=0;
    for(int i=0;i<n;i++){ scanf("%lld",&a[i]); total+=a[i]; }
    long long best=a[0], cur=a[0], worst=a[0], cw=a[0];
    for(int i=1;i<n;i++){
        cur = max(a[i], cur+a[i]); best=max(best,cur);
        cw = min(a[i], cw+a[i]); worst=min(worst,cw);
    }
    long long gain;
    if(c>1) gain = (c-1)*best; else gain = (c-1)*worst;
    if(gain<0) gain=0;
    printf("%lld\n", total+gain);
    return 0;
}
