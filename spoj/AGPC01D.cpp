#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, m;
        string A, B;
        cin >> n >> m >> A >> B;
        map<char,int> cntA, cntB;
        for(char c : A) ++cntA[c];
        for(char c : B) ++cntB[c];
        int ans = INT_MAX;
        for(auto &p : cntB) {
            char c = p.first;
            int need = p.second;
            if(cntA[c]==0) { ans = 0; break; }
            ans = min(ans, cntA[c]/need);
        }
        cout << ans << endl;
    }
    return 0;
}