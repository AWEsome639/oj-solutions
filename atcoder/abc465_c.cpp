#include <cstdio>
const int MAXN = 500005;
int dq[2*MAXN]; int head=MAXN, tail=MAXN; // [head,tail)
int main(){
    int n; static char s[500005];
    if(scanf("%d %s",&n,s)!=2) return 0;
    int rev=0;
    for(int k=1;k<=n;k++){
        if(s[k-1]=='o'){
            rev^=1;
            if(rev==0) dq[--head]=k; else dq[tail++]=k;
        } else {
            if(rev==0) dq[tail++]=k; else dq[--head]=k;
        }
    }
    for(int i=0;i<n;i++){
        int v = rev==0 ? dq[head+i] : dq[tail-1-i];
        printf("%d", v);
        putchar(i+1<n?' ':'\n');
    }
    return 0;
}
