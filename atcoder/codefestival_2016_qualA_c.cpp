#include <bits/stdc++.h>
using namespace std;

int main(){
    string s;
    long long K;
    if(!(cin >> s)) return 0;
    cin >> K;
    int n = (int)s.size();
    for(int i = 0; i < n; i++){
        int v = s[i] - 'a';
        int cost = (26 - v) % 26;     // steps needed to reach 'a'
        if(cost > 0 && (long long)cost <= K){
            s[i] = 'a';
            K -= cost;
        }
    }
    // leftover operations must all be spent; dump them on the last letter
    s[n - 1] = (char)('a' + ((s[n - 1] - 'a' + K % 26) % 26));
    cout << s << "\n";
    return 0;
}
