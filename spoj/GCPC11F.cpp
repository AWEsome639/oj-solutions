#include <bits/stdc++.h>
using namespace std;
int main(){
    int c;
    if(scanf("%d",&c)!=1) return 0;
    string line; getline(cin,line);
    for(int tc=0;tc<c;tc++){
        if(!getline(cin,line)) line="";
        if(!line.empty() && line.back()=='\r') line.pop_back();
        int cnt[26]={0};
        for(char ch: line) if(ch>='A'&&ch<='Z') cnt[ch-'A']++;
        int mx=0;
        for(int i=0;i<26;i++) mx=max(mx,cnt[i]);
        int who=-1, ties=0;
        if(mx>0){
            for(int i=0;i<26;i++) if(cnt[i]==mx){ who=i; ties++; }
        } else {
            // no letters at all: ambiguous? treat as not possible
            ties=2;
        }
        if(ties!=1){
            printf("NOT POSSIBLE\n");
        } else {
            int d=(who-('E'-'A')+26)%26;
            string dec=line;
            for(char &ch: dec){
                if(ch>='A'&&ch<='Z') ch=char('A'+(ch-'A'-d+26)%26);
            }
            printf("%d %s\n", d, dec.c_str());
        }
    }
    return 0;
}
