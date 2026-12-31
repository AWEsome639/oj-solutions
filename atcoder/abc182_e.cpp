#include <bits/stdc++.h>
using namespace std;
int main(){
    int H,W,N,M;
    if(scanf("%d %d %d %d",&H,&W,&N,&M)!=4) return 0;
    vector<char> g((size_t)H*W, '.');
    vector<char> lit((size_t)H*W, 0);
    for(int i=0;i<N;i++){ int a,b; scanf("%d %d",&a,&b); g[(size_t)(a-1)*W+(b-1)]='L'; }
    for(int i=0;i<M;i++){ int c,d; scanf("%d %d",&c,&d); g[(size_t)(c-1)*W+(d-1)]='#'; }
    for(int i=0;i<H;i++){
        bool on=false;
        for(int j=0;j<W;j++){
            size_t p=(size_t)i*W+j;
            if(g[p]=='#') on=false;
            else { if(g[p]=='L') on=true; if(on) lit[p]=1; }
        }
        on=false;
        for(int j=W-1;j>=0;j--){
            size_t p=(size_t)i*W+j;
            if(g[p]=='#') on=false;
            else { if(g[p]=='L') on=true; if(on) lit[p]=1; }
        }
    }
    for(int j=0;j<W;j++){
        bool on=false;
        for(int i=0;i<H;i++){
            size_t p=(size_t)i*W+j;
            if(g[p]=='#') on=false;
            else { if(g[p]=='L') on=true; if(on) lit[p]=1; }
        }
        on=false;
        for(int i=H-1;i>=0;i--){
            size_t p=(size_t)i*W+j;
            if(g[p]=='#') on=false;
            else { if(g[p]=='L') on=true; if(on) lit[p]=1; }
        }
    }
    long long ans=0;
    for(size_t p=0;p<(size_t)H*W;p++) if(g[p]!='#' && lit[p]) ans++;
    printf("%lld\n",ans);
    return 0;
}
