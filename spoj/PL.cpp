#include <bits/stdc++.h>
using namespace std;
int main(){
    static char buf[1<<20];
    string s;
    while(true){
        s.clear();
        bool any=false;
        char c;
        while(true){
            if(scanf("%c",&c)!=1) break;
            if(c=='\n'||c=='\r'){ any=true; break; }
            if(!isspace((unsigned char)c)){ s.push_back(c); any=true; }
            else any=true;
        }
        if(s.empty()){
            if(scanf("%c",&c)!=1 && !any) break;
            if(!any) break;
            continue;
        }
        int cnt[26]={0};
        for(char ch: s) cnt[ch-'a']++;
        int odd=0;
        for(int i=0;i<26;i++) if(cnt[i]&1) odd++;
        printf("%d\n", odd<=1?1:-1);
    }
    return 0;
}
