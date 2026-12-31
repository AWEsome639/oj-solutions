#include <bits/stdc++.h>
using namespace std;
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int N; scanf("%d",&N);
        char buf[300005]; scanf("%s", buf);
        string S(buf);
        int firstB=-1;
        for(int i=0;i<(int)S.size();i++) if(S[i]=='B'){ firstB=i; break; }
        bool ok = (firstB!=-1);
        for(int i=firstB;i>=0 && ok;i--){
        }
        if(ok){
            for(int i=0;i<(int)S.size();i++){
                if(i<firstB && S[i]!='A'){ ok=false; break; }
                if(i>=firstB && S[i]!='B'){ ok=false; break; }
            }
        }
        printf("%c\n", ok?'B':'A');
    }
    return 0;
}
