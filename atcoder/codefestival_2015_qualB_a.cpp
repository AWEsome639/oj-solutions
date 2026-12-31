#include <cstdio>
#include <cstring>
int main(){
    char s[16];
    if(scanf("%15s",s)!=1) return 0;
    int n=(int)strlen(s);
    for(int i=0;i<n;i++) putchar(s[i]);
    for(int i=n-1;i>=0;i--) putchar(s[i]);
    putchar('\n');
    return 0;
}
