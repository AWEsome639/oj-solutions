#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int N, Q; string str;
    cin >> N >> Q;
    vector<long long> A(N);
    for (int i=0;i<N;i++) cin >> A[i];
    cin >> str;
    int pos = 0;
    long long ans = 0;
    for (char c : str){
        if (c == 'R') pos = (pos + 1) % N;
        else pos = (pos - 1 + N) % N;
        ans += A[pos];
    }
    cout << ans << "\n";
    return 0;
}
