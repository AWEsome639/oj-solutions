#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
bool lucky(ll x){
    if(x<=0) return false;
    while(x){ ll d=x%10; if(d!=4&&d!=7) return false; x/=10; }
    return true;
}
ll fact[20];
// 统计 [1, x] 中幸运数个数（按位数：len 位有 2^len 个，逐步构造）
ll countLucky(ll x){
    if(x<=0) return 0;
    // 转成数字串
    vector<int> d;
    ll t=x;
    while(t){ d.push_back(t%10); t/=10; }
    reverse(d.begin(), d.end());
    int L=d.size();
    ll cnt=0;
    // 更短的位数
    for(int len=1;len<L;len++) cnt += (ll)1<<len;
    // 同长度：逐位比较
    for(int i=0;i<L;i++){
        // 该位可填 4 或 7
        for(int c: {4,7}){
            if(c<d[i]){
                // 剩余位任意 4/7
                cnt += (ll)1<<(L-i-1);
            }
        }
        if(d[i]!=4 && d[i]!=7) return cnt;   // 该位不是 4/7，后续都不可能
    }
    cnt += 1;   // x 本身是幸运数
    return cnt;
}
int main(){
    ll n,k;
    if(scanf("%lld %lld",&n,&k)!=2)return 0;
    fact[0]=1;
    for(int i=1;i<=18;i++) fact[i]=fact[i-1]*i;
    // 找最小 m 使 m! >= k
    int m=5;
    for(int i=1;i<=18;i++) if(fact[i]>=k){ m=i; break; }
    if(k>fact[18]) { printf("-1\n"); return 0; }
    if(m>n){ printf("-1\n"); return 0; }
    ll ans=countLucky(n-m);
    // 后缀 m 个位置：位置 n-m+1..n，值 n-m+1..n 的第 k 个排列
    vector<ll> rem;
    for(ll v=n-m+1; v<=n; v++) rem.push_back(v);
    ll kk=k-1;
    for(int t=0;t<m;t++){
        int idx = (int)(kk / fact[m-1-t]);
        kk %= fact[m-1-t];
        ll val = rem[idx];
        rem.erase(rem.begin()+idx);
        ll pos = n-m+1+t;
        if(lucky(pos) && lucky(val)) ans++;
    }
    printf("%lld\n", ans);
    return 0;
}
