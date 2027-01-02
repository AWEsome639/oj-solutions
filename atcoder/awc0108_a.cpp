#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int N; cin >> N;
    vector<long long> A(N);
    long long sum = 0;
    for (int i=0;i<N;i++){ cin >> A[i]; sum += A[i]; }
    long long best = -1; int idx = 1;
    for (int i=0;i<N;i++){
        long long d = llabs((long long)N*A[i] - sum);
        if (d > best){ best = d; idx = i+1; }
    }
    cout << idx << "\n";
    return 0;
}
