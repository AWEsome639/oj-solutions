// P1094 [NOIP2007 普及组] 纪念品分组
// n 件纪念品，每组至多 2 件且价格和不超过 w，求最少组数。
// 价格升序后双指针：最贵的尽量和最便宜的一组，配不上就自己一组。
#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
int main(){
    int w,n;
    if(scanf("%d %d",&w,&n)!=2) return 0;
    vector<int> a(n);
    for(int i=0;i<n;i++) scanf("%d",&a[i]);
    sort(a.begin(),a.end());
    int l=0,r=n-1,cnt=0;
    while(l<=r){
        if(l==r){ cnt++; break; }
        if(a[l]+a[r]<=w){ cnt++; l++; r--; }
        else { cnt++; r--; }
    }
    printf("%d\n", cnt);
    return 0;
}
