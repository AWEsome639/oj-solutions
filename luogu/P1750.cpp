#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
int n,c;
vector<int> a;
// 稀疏表求区间最小值
vector<vector<int>> st;
vector<int> lg;
void build(){
    int K=1; while((1<<K)<=n) K++;
    st.assign(K, vector<int>(n,0));
    for(int i=0;i<n;i++) st[0][i]=a[i];
    for(int k=1;k<K;k++) for(int i=0;i+(1<<k)<=n;i++) st[k][i]=min(st[k-1][i], st[k-1][i+(1<<(k-1))]);
    lg.assign(n+2,0);
    for(int i=2;i<=n+1;i++) lg[i]=lg[i/2]+1;
}
int qmin(int l,int r){   // [l,r]
    if(l>r) return 1e9+7;
    int k=lg[r-l+1];
    return min(st[k][l], st[k][r-(1<<k)+1]);
}
int main(){
    if(scanf("%d %d",&n,&c)!=2)return 0;
    a.assign(n,0);
    for(int i=0;i<n;i++){ if(scanf("%d",&a[i])!=1) return 0; }
    build();
    vector<int> stk;
    vector<int> out;
    int nxt=0;
    while((int)out.size()<n){
        int capLeft = c - (int)stk.size();      // 还能压入几个
        int canPushTo = min(n-1, nxt+capLeft-1);
        int mnInput = (capLeft>0 && nxt<n) ? qmin(nxt, canPushTo) : (int)1e9+7;
        int top = stk.empty()? (int)1e9+7 : stk.back();
        if(top<=mnInput){
            out.push_back(top); stk.pop_back();
        } else {
            // 压入直到最小值出现在栈顶
            while(nxt<n && a[nxt]!=mnInput){ stk.push_back(a[nxt]); nxt++; }
            // 现在 a[nxt] == mnInput
            out.push_back(a[nxt]); nxt++;
        }
    }
    for(int i=0;i<n;i++) printf("%d%c", out[i], i==n-1?'\n':' ');
    return 0;
}
