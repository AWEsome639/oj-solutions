#include <cstdio>
#include <algorithm>
#include <vector>
using namespace std;

int main(){
    int n;
    if(scanf("%d",&n)!=1) return 0;
    vector<long long> a(n);
    for(int i=0;i<n;i++) scanf("%lld",&a[i]);
    sort(a.begin(),a.end());
    long long ans=0;
    if(n==2){
        long long d=a[1]-a[0];
        ans=2*d*d;
    } else {
        ans += (a[1]-a[0])*(a[1]-a[0]);
        ans += (a[n-1]-a[n-2])*(a[n-1]-a[n-2]);
        for(int i=0;i+2<n;i++){
            long long d=a[i+2]-a[i];
            ans += d*d;
        }
    }
    printf("%lld\n",ans);
    return 0;
}
