#include <bits/stdc++.h>
using namespace std;

long long K;
vector<vector<long long>> bucket;
unordered_map<long long,bool> fail;
vector<long long> ans;

bool dfs(long long n, int depth){
    if(n==0) return true;
    if(depth>70) return false;
    auto it=fail.find(n);
    if(it!=fail.end()) return it->second;
    long long r=((n%K)+K)%K;
    for(long long d: bucket[r]){
        long long n2=(n-d)/K;
        ans.push_back(d);
        if(dfs(n2,depth+1)) return true;
        ans.pop_back();
    }
    fail[n]=false;
    return false;
}

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int Q,D,M;
    cin >> K >> Q >> D >> M;
    bucket.assign(K, {});
    bool hasZero=false;
    for(int i=0;i<D;i++){
        long long a; cin >> a;
        if(a==0) hasZero=true;
        long long r=((a%K)+K)%K;
        bucket[r].push_back(a);
    }
    while(Q--){
        long long n; cin >> n;
        ans.clear(); fail.clear();
        if(n==0){
            if(hasZero) cout << 0 << '\n';
            else cout << "IMPOSSIBLE\n";
            continue;
        }
        if(dfs(n,0)){
            reverse(ans.begin(),ans.end());
            for(int i=0;i<(int)ans.size();i++){
                cout << ans[i] << (i+1==(int)ans.size()?'\n':' ');
            }
        } else {
            cout << "IMPOSSIBLE\n";
        }
    }
    return 0;
}
// Time: O(Q * depth * D), Memory: O(D + state)
