#include <bits/stdc++.h>
using namespace std;
int main(){
    int t;
    if(scanf("%d",&t)!=1) return 0;
    while(t--){
        int key; scanf("%d",&key);
        string s; cin >> s;
        int shift=key%26;
        bool invert = (key>=26 && key<=51);
        string out;
        out.reserve(s.size());
        for(char ch: s){
            if(ch=='.'){ out.push_back(' '); continue; }
            if(ch>='a'&&ch<='z'){
                int idx=(ch-'a'+shift)%26;
                if(invert) out.push_back(char('A'+idx));
                else out.push_back(char('a'+idx));
            } else if(ch>='A'&&ch<='Z'){
                int idx=(ch-'A'+shift)%26;
                if(invert) out.push_back(char('a'+idx));
                else out.push_back(char('A'+idx));
            } else out.push_back(ch);
        }
        printf("%s\n", out.c_str());
    }
    return 0;
}
