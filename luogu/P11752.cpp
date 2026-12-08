#include <cstdio>
#include <string>
#include <vector>
using namespace std;
typedef long long ll;
int main(){
    int n,m;
    if(scanf("%d %d",&n,&m)!=2)return 0;
    vector<string> g(n);
    char buf[5005];
    for(int i=0;i<n;i++){ if(scanf("%s",buf)!=1) return 0; g[i]=buf; }
    // 枚举行上界 top，向下扩展 bottom，维护每列「top..bottom 内 # 的个数」cnt[j]
    // 对每行区间用双指针数出「# 总数 <= 1」的列区间数
    vector<int> cnt(m,0);
    ll ans=0;
    for(int top=0; top<n; top++){
        for(int j=0;j<m;j++) cnt[j]=0;
        for(int bot=top; bot<n; bot++){
            for(int j=0;j<m;j++) if(g[bot][j]=='#') cnt[j]++;
            // 双指针：窗口 [l, r] 内 sum cnt <= 1
            int l=0; ll s=0;
            for(int r=0;r<m;r++){
                s+=cnt[r];
                while(s>1 && l<=r){ s-=cnt[l]; l++; }
                ans += (r-l+1);
            }
        }
    }
    printf("%lld\n",ans);
    return 0;
}
