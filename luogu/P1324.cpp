#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
int main(){
    int n,m;
    if(scanf("%d %d",&n,&m)!=2)return 0;
    vector<ll> h(n-1), v(m-1);
    for(int i=0;i<n-1;i++){ if(scanf("%lld",&h[i])!=1) return 0; }
    for(int i=0;i<m-1;i++){ if(scanf("%lld",&v[i])!=1) return 0; }
    // 贪心：所有切线的代价从大到小处理；横切一次代价×（已切竖线数+1），竖切同理
    sort(h.rbegin(), h.rend());
    sort(v.rbegin(), v.rend());
    ll ans=0;
    int i=0,j=0;
    int hCut=1, vCut=1;   // 已切的横/竖线段数
    while(i<n-1 || j<m-1){
        if(j>=m-1 || (i<n-1 && h[i]>=v[j])){ ans += h[i]*vCut; i++; hCut++; }
        else { ans += v[j]*hCut; j++; vCut++; }
    }
    printf("%lld\n", ans);
    return 0;
}
