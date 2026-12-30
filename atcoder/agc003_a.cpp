#include <cstdio>
#include <cstring>
int main(){
    char s[1005]; if(scanf("%s",s)!=1) return 0;
    bool N=0,S=0,E=0,W=0;
    for(int i=0;s[i];i++){ if(s[i]=='N')N=1; else if(s[i]=='S')S=1; else if(s[i]=='E')E=1; else W=1; }
    if(N==S && E==W) printf("Yes\n"); else printf("No\n");
    return 0;
}
