#include <bits/stdc++.h>
static char buf[1100005];
static char leftSide[1100005], rightSide[1100005];
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    while(T--){
        if(scanf("%s",buf)!=1) break;
        int L=0,R=0;
        for(char *p=buf;*p;p++){
            char c=*p;
            if(c=='<'){ if(L>0){ rightSide[R++]=leftSide[--L]; } }
            else if(c=='>'){ if(R>0){ leftSide[L++]=rightSide[--R]; } }
            else if(c=='-'){ if(L>0) L--; }
            else leftSide[L++]=c;
        }
        fwrite(leftSide,1,(size_t)L,stdout);
        for(int i=R-1;i>=0;i--) putchar(rightSide[i]);
        putchar('\n');
    }
    return 0;
}
