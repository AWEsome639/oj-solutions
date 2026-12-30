#include <cstdio>
int a[200005], b[200005];
int main(){
    int n; if(scanf("%d",&n)!=1) return 0;
    for(int i=0;i<n;i++) scanf("%d",&a[i]);
    for(int i=0;i<n;i++) scanf("%d",&b[i]);
    int p=0;
    while(p<n && a[p]==b[p]) p++;
    if(p==n){ printf("Yes\n"); return 0; }
    int q=n-1;
    while(q>=0 && a[q]==b[q]) q--;
    // option1: move a[p] to q: b[p..q] = a[p+1..q] + a[p]
    bool ok1=true;
    for(int i=p;i<q;i++) if(b[i]!=a[i+1]) ok1=false;
    if(b[q]!=a[p]) ok1=false;
    // option2: move a[q] to p: b[p..q] = a[q] + a[p..q-1]
    bool ok2=true;
    if(b[p]!=a[q]) ok2=false;
    for(int i=p+1;i<=q;i++) if(b[i]!=a[i-1]) ok2=false;
    printf("%s\n", (ok1||ok2)?"Yes":"No");
    return 0;
}
