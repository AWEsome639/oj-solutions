#include <cstdio>
#include <algorithm>
using namespace std;
int a[200005], b[200005];
int main(){
    int n,k; if(scanf("%d %d",&n,&k)!=2) return 0;
    for(int i=0;i<n;i++){ scanf("%d",&a[i]); b[i]=a[i]; }
    sort(b,b+n);
    int lo=-1, hi=-1;
    for(int i=0;i<n;i++) if(a[i]!=b[i]){ if(lo<0) lo=i; hi=i; }
    if(lo<0){ printf("Yes\n"); return 0; }
    // need window length k containing [lo,hi]
    int need = hi-lo+1;
    if(need>k){ printf("No\n"); return 0; }
    // choose start i (1-based) with i<=lo+1 and i+k-1>=hi+1
    int i = lo+1; // latest allowed start
    if(i-1+0>=0 && i+k-1>=hi+1 && i>=1 && i<=n-k+1) printf("Yes\n"); else printf("No\n");
    return 0;
}
