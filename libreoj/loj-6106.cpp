#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n; long long k;
    cin >> n >> k;
    vector<long long> pos; // positive payoffs, sorted asc
    long long z = 0, alive = 0;
    for(int i=1;i<=n;i++){
        long long v; cin >> v;
        long long c = v - 1; if(c < 0) c = 0;
        bool fail = false;
        if(c > alive) fail = true;
        long long sum = 0;
        long long ztake = 0, ptake = 0;
        if(!fail){
            ztake = min(z, c);
            ptake = c - ztake;
            if(ptake > (long long)pos.size()) fail = true;
            else{
                sum = ztake;
                for(long long j=0;j<ptake && !fail;j++){
                    if(sum > k - (pos[j]+1)){ fail=true; break; }
                    sum += pos[j] + 1;
                }
            }
        }
        if(fail){
            cout << -1 << '\n';
            continue;
        }
        long long rem = k - sum;
        vector<long long> np;
        for(long long j=0;j<ztake;j++) np.push_back(1);
        for(long long j=0;j<ptake;j++) np.push_back(pos[j]+1);
        if(rem > 0) np.push_back(rem);
        sort(np.begin(), np.end());
        pos.swap(np);
        alive++;
        z = alive - (long long)pos.size();
        cout << rem << '\n';
    }
    return 0;
}
// Time: O(n log n), Memory: O(n)
