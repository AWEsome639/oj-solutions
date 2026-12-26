#include <bits/stdc++.h>
using namespace std;
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    while(T--){
        string s; cin >> s;
        int r252=0, r525=0;
        for(char ch: s){
            int d=ch-'0';
            r252=(r252*10+d)%252;
            r525=(r525*10+d)%525;
        }
        printf("%s %s\n", r252==0?"Yes":"No", r525==0?"Yes":"No");
    }
    return 0;
}
