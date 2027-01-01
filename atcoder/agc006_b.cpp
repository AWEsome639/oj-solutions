#include <bits/stdc++.h>
int main(){
    int N, x;
    if(scanf("%d %d",&N,&x)!=2) return 0;
    int m = 2*N-1;
    if(x==1 || x==m){ printf("No\n"); return 0; }
    std::vector<int> a(m+1, 0);
    a[N-1]=x-1; a[N]=x; a[N+1]=x+1;
    std::vector<int> rest;
    for(int v=1; v<=m; v++){
        if(v==x-1 || v==x || v==x+1) continue;
        rest.push_back(v);
    }
    int ptr=0;
    for(int i=1;i<=m;i++){
        if(a[i]==0) a[i]=rest[ptr++];
    }
    printf("Yes\n");
    for(int i=1;i<=m;i++) printf("%d\n", a[i]);
    return 0;
}
