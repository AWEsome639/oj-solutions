#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int N, K; cin >> N >> K;
    vector<long long> H(N);
    for (int i=0;i<N;i++) cin >> H[i];
    int run = 1;
    for (int i=1;i<N;i++){
        if (H[i] == H[i-1]) run++;
        else run = 1;
        if (run >= K){ cout << "Yes\n"; return 0; }
    }
    if (K == 1 && N >= 1){ cout << "Yes\n"; return 0; }
    cout << "No\n";
    return 0;
}
