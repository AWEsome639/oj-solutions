#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int N,M,Q;
vector<ll> bit;
void add(int i,ll v){ for(;i<=N;i+=i&-i) bit[i]+=v; }
ll sum(int i){ ll r=0; for(;i>0;i-=i&-i) r+=bit[i]; return r; }
ll range(int l,int r){ return sum(r)-sum(l-1); }

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    cin >> N >> M >> Q;
    vector<int> L(N+1);
    vector<ll> A(N+1);
    vector<vector<int>> line(M+1);
    for(int i=1;i<=N;i++){ cin >> L[i]; line[L[i]].push_back(i); }
    for(int i=1;i<=N;i++) cin >> A[i];
    bit.assign(N+1,0);
    for(int i=1;i<=N;i++) add(i,A[i]);
    while(Q--){
        int op; cin >> op;
        if(op==1){
            int l,r; cin >> l >> r;
            cout << range(l,r) << "\n";
        } else {
            int x; cin >> x;
            auto &ids=line[x];
            int s=ids.size();
            vector<ll> old(s);
            for(int p=0;p<s;p++) old[p]=A[ids[p]];
            for(int p=0;p<s;p++){
                ll nv=old[(p-1+s)%s];
                add(ids[p], nv-A[ids[p]]);
                A[ids[p]]=nv;
            }
        }
    }
    return 0;
}
// Time: O((N+Q*line) log N), Memory: O(N)
