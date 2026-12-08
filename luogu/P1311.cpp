#include <cstdio>
#include <vector>
using namespace std;
int main(){
    int n,k,p;
    if(scanf("%d %d %d",&n,&k,&p)!=3)return 0;
    vector<int> col(n), cost(n);
    for(int i=0;i<n;i++){ if(scanf("%d %d",&col[i],&cost[i])!=2) return 0; }
    long long ans=0;
    vector<long long> total(k,0);     // 已扫过的同色总数
    int lastCafe=-1;
    vector<long long> bad(k,0);       // 在 lastCafe 之后出现的同色数（不能作左端点）
    for(int r=0;r<n;r++){
        if(cost[r]<=p){
            // 新的咖啡店，之前的 bad 全部转为合法
            for(int c=0;c<k;c++) bad[c]=0;
            lastCafe=r;
            // 注意：r 自身作为右端点时，左端点应来自 total（不含 r），且 lastCafe=r 意味着 i<=r 都合法
            ans += total[col[r]];
        } else {
            ans += total[col[r]] - bad[col[r]];
            bad[col[r]]++;
        }
        total[col[r]]++;
    }
    printf("%lld\n", ans);
    return 0;
}
