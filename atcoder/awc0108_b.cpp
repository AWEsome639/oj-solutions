#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    const string P = "sayounara";
    int N; cin >> N;
    for (int i=0;i<N;i++){
        string s; cin >> s;
        int p = 0;
        for (char c : s){
            if (p < (int)P.size() && c == P[p]) p++;
        }
        cout << (p == (int)P.size() ? "Yes" : "No") << "\n";
    }
    return 0;
}
