#include <bits/stdc++.h>
using namespace std;
int main(){
    string s;
    int tc=0;
    while(cin >> s){
        tc++;
        long long ans=0;
        if(!s.empty() && s[0]=='1') ans++;
        for(size_t i=1;i<s.size();i++) if(s[i]!=s[i-1]) ans++;
        cout << "Game #" << tc << ": " << ans << '\n';
    }
    return 0;
}
