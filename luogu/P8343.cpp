// P8343 [COCI 2021/2022 #6] Zemljište
// 权值 f(m)=|m-a|+|m-b| = |a-b| + 2*dist(m, [min,max])。只需找与区间距离最小的子矩阵和。
// 做法：枚举上下边界（O(r^2)），维护每列的和，再用双指针（列和全正 ⇒ 单调）找最接近 [a,b] 的列区间。
// 若 r>s 先转置，使外层枚举较小的一维，复杂度 O(min(r,s)^2 * max(r,s))。
#include <cstdio>
#include <algorithm>
using namespace std;
typedef long long ll;
static int R,S;
static ll g[502][502];
static ll colSum[502], pre[502];
int main(){
    int r,s; ll a,b;
    if(scanf("%d %d %lld %lld",&r,&s,&a,&b)!=4) return 0;
    for(int i=0;i<r;i++) for(int j=0;j<s;j++) scanf("%lld",&g[i][j]);
    if(r>s){
        static ll t[502][502];
        for(int i=0;i<r;i++) for(int j=0;j<s;j++) t[j][i]=g[i][j];
        for(int i=0;i<s;i++) for(int j=0;j<r;j++) g[i][j]=t[i][j];
        swap(r,s);
    }
    R=r; S=s;
    ll low=min(a,b), high=max(a,b);
    ll best=(ll)4e18;
    for(int top=0; top<R; top++){
        for(int j=0;j<S;j++) colSum[j]=0;
        for(int bot=top; bot<R; bot++){
            for(int j=0;j<S;j++) colSum[j]+=g[bot][j];
            pre[0]=0;
            for(int j=0;j<S;j++) pre[j+1]=pre[j]+colSum[j];
            int rr=1;
            for(int l=1; l<=S && best>0; l++){
                if(rr<l) rr=l;
                while(rr<=S && pre[rr]-pre[l-1] < low) rr++;
                if(rr<=S){
                    ll sum=pre[rr]-pre[l-1];
                    if(sum<=high){ best=0; break; }
                    ll d=sum-high;
                    if(d<best) best=d;
                }
                if(rr-1>=l){
                    ll sum=pre[rr-1]-pre[l-1];
                    ll d=low-sum;
                    if(d<best) best=d;
                }
            }
            if(best==0) break;
        }
        if(best==0) break;
    }
    printf("%lld\n", (high-low)+2*best);
    return 0;
}
