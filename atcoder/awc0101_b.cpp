#include <bits/stdc++.h>
using namespace std;
int N;
vector<long long> A;
bool ok(long long X){
    int extra = 0;
    for (int i=0;i<N;i++){
        if (A[i] <= X + extra) extra = 1;
        else return false;
    }
    return true;
}
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    cin >> N; A.assign(N,0);
    for (int i=0;i<N;i++) cin >> A[i];
    long long lo=1, hi=1000000000LL;
    while (lo < hi){
        long long mid = lo + (hi-lo)/2;
        if (ok(mid)) hi = mid; else lo = mid+1;
    }
    cout << lo << "\n";
    return 0;
}
