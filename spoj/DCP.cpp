#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int T;
    cin >> T;
    for(int caseNum=1; caseNum<=T; ++caseNum) {
        ll N, M;
        cin >> N >> M;
        if(N > M) swap(N, M);
        ll total = M - N + 1;
        auto even_cnt = [](ll X) -> ll {
            if(X <= 0) return 0;
            return (X + 2) / 3;
        };
        ll even = even_cnt(M) - even_cnt(N-1);
        ll odd = total - even;
        cout << "Case " << caseNum << ":\n";
        cout << "Odd = " << odd << "\n";
        cout << "Even = " << even << "\n";
    }
    return 0;
}