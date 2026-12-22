#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    cin >> T;
    for(int tc=1; tc<=T; ++tc) {
        int K;
        cin >> K;
        vector<int> C(K);
        for(int i=0;i<K;++i) cin >> C[i];
        bool bad = false;
        for(int i=1;i<K;++i) {
            if(C[i]-C[i-1]==1) {
                bad=true; break;
            }
        }
        cout << "Case #" << tc << ": " << (bad?"Oh no!":"Survival!") << endl;
    }
    return 0;
}