#include <cstdio>
#include <cstring>
static char s[50005];
int main(){
    if(scanf("%s",s)!=1) return 0;
    int n=(int)strlen(s);
    if(n==2){ printf("dict\n"); return 0; }
    int p=1;
    if(s[p]=='{'){ int d=0; while(p<n){ if(s[p]=='{') d++; else if(s[p]=='}'){ d--; if(d==0){ p++; break; } } p++; } }
    else { while(p<n && s[p]>='0'&&s[p]<='9') p++; }
    if(p<n && s[p]==':') printf("dict\n");
    else printf("set\n");
    return 0;
}
