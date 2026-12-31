#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    string T;
    if(!(cin >> N)) return 0;
    cin >> T;
    int m = (int)T.size();
    vector<string> S(N);
    for(int i = 0; i < N; i++) cin >> S[i];

    vector<int> pre(N, 0), suf(N, 0);
    for(int i = 0; i < N; i++){
        const string &s = S[i];
        int k = 0;
        for(size_t j = 0; j < s.size() && k < m; j++){
            if(s[j] == T[k]) k++;
        }
        pre[i] = k;
        k = m - 1;
        for(int j = (int)s.size() - 1; j >= 0 && k >= 0; j--){
            if(s[j] == T[k]) k--;
        }
        suf[i] = m - 1 - k;   // how many trailing characters of T are matched
    }
    vector<int> q = suf;
    sort(q.begin(), q.end());
    long long ans = 0;
    for(int i = 0; i < N; i++){
        int need = m - pre[i];
        if(need <= 0){ ans += N; continue; }
        ans += q.end() - lower_bound(q.begin(), q.end(), need);
    }
    cout << ans << "\n";
    return 0;
}
