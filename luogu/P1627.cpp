#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
int main(){
    int n,b;
    if(scanf("%d %d",&n,&b)!=2)return 0;
    vector<int> a(n);
    int p=-1;
    for(int i=0;i<n;i++){ if(scanf("%d",&a[i])!=1) return 0; if(a[i]==b) p=i; }
    // 左：sum(i..p)，右：sum(p..j)，大于 b 记 +1，小于 -1，等于 0
    vector<int> L(2*n+5,0), R(2*n+5,0);
    int off=n+2;
    int s=0;
    for(int i=p;i>=0;i--){
        if(a[i]>b) s++;
        else if(a[i]<b) s--;
        L[s+off]++;
    }
    s=0;
    for(int j=p;j<n;j++){
        if(a[j]>b) s++;
        else if(a[j]<b) s--;
        R[s+off]++;
    }
    ll ans=0;
    for(int d=-n;d<=n;d++){
        int x=d+off, y=-d+off;
        if(x<0||x>=2*n+5||y<0||y>=2*n+5) continue;
        ans += (ll)L[x]*R[y];
    }
    printf("%lld\n", ans);
    return 0;
}
