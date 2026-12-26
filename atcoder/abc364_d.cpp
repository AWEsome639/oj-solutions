#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, Q;
    cin >> N >> Q;
    vector<long long> a(N);
    for(int i = 0; i < N; i++) cin >> a[i];
    sort(a.begin(), a.end());
    for(int j = 0; j < Q; j++){
        long long b;
        int k;
        cin >> b >> k;
        // Binary search on the answer d (distance).
        // Count how many A_i have |a_i - b| <= d.
        // Find smallest d such that count >= k.
        long long lo = 0, hi = 200000000LL; // max distance is 2e8
        while(lo < hi){
            long long mid = (lo + hi) / 2;
            // count of a_i in [b - mid, b + mid]
            long long left = b - mid, right = b + mid;
            int cnt = (int)(upper_bound(a.begin(), a.end(), right) - lower_bound(a.begin(), a.end(), left));
            if(cnt >= k) hi = mid;
            else lo = mid + 1;
        }
        cout << lo << "\n";
    }
    return 0;
}
