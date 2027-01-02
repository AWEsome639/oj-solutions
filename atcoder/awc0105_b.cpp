#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int N; long long P; cin >> N >> P;
    vector<long long> S(N);
    for (int i=0;i<N;i++) cin >> S[i];
    sort(S.begin(), S.end());
    long long used = 0; int cnt = 0;
    for (int i=0;i<N;i++){
        if (used + S[i] <= P){ used += S[i]; cnt++; }
        else break;
    }
    cout << cnt << "\n";
    return 0;
}
