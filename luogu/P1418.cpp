#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
int n,m;
vector<ll> R, C;
// Gale-Ryser：行和 rr（长度 nr）、列和 cc（长度 m）是否存在 0/1 矩阵
bool gale(vector<ll> rr, vector<ll> cc){
    ll s1=0,s2=0;
    for(ll x:rr) if(x>0) s1+=x;
    for(ll x:cc) if(x>0) s2+=x;
    if(s1!=s2) return false;
    sort(rr.rbegin(), rr.rend());
    sort(cc.rbegin(), cc.rend());
    // 前缀和检查
    vector<ll> pre(m+1,0);
    for(int j=0;j<m;j++) pre[j+1]=pre[j]+cc[j];
    for(int k=1;k<=m;k++){
        ll lhs=pre[k];
        ll rhs=0;
        for(ll x:rr) rhs += min(x,(ll)k);
        if(lhs>rhs) return false;
    }
    return true;
}
int main(){
    if(scanf("%d %d",&n,&m)!=2)return 0;
    R.assign(n,0); C.assign(m,0);
    for(int i=0;i<n;i++){ if(scanf("%lld",&R[i])!=1) return 0; }
    for(int j=0;j<m;j++){ if(scanf("%lld",&C[j])!=1) return 0; }
    vector<ll> rem=C;
    vector<vector<int>> ans(n, vector<int>(m,0));
    for(int i=0;i<n;i++){
        ll rr=R[i];
        for(int j=0;j<m;j++){
            // 试 0：当前行剩余 rr 个 1 必须放在 j+1..m-1
            bool okZero=true;
            if(rr> (ll)(m-1-j)) okZero=false;
            else{
                vector<ll> cc=rem;
                // 当前行从 j+1..m-1 中剩余最大者取 rr 个
                vector<int> idx;
                for(int t=j+1;t<m;t++) if(cc[t]>0) idx.push_back(t);
                sort(idx.begin(), idx.end(), [&](int a,int b){ return cc[a]>cc[b]; });
                if((ll)idx.size()<rr) okZero=false;
                else for(int k=0;k<(int)rr;k++) cc[idx[k]]--;
                if(okZero){
                    vector<ll> rows;
                    for(int t=i+1;t<n;t++) rows.push_back(R[t]);
                    if(!gale(rows, cc)) okZero=false;
                }
            }
            if(okZero){
                ans[i][j]=0;
            } else {
                ans[i][j]=1;
                rem[j]--;
                rr--;
            }
        }
    }
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++) printf("%d", ans[i][j]);
        printf("\n");
    }
    return 0;
}
