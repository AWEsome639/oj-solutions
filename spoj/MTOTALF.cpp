#include <bits/stdc++.h>
using namespace std;
static long long cap[52][52];
static int id(char c){
    if(c>='A'&&c<='Z') return c-'A';
    return 26 + (c-'a');
}
int main(){
    int N;
    if(scanf("%d",&N)!=1) return 0;
    for(int i=0;i<N;i++){
        char a,b; long long f;
        scanf(" %c %c %lld",&a,&b,&f);
        int u=id(a), v=id(b);
        cap[u][v]+=f;
        cap[v][u]+=f;
    }
    int S=id('A'), T=id('Z');
    long long flow=0;
    while(true){
        int parent[52]; fill(parent,parent+52,-1);
        queue<int> q; q.push(S); parent[S]=S;
        while(!q.empty() && parent[T]==-1){
            int u=q.front(); q.pop();
            for(int v=0;v<52;v++){
                if(parent[v]==-1 && cap[u][v]>0){
                    parent[v]=u; q.push(v);
                }
            }
        }
        if(parent[T]==-1) break;
        long long aug=LLONG_MAX;
        int v=T;
        while(v!=S){ int u=parent[v]; aug=min(aug, cap[u][v]); v=u; }
        v=T;
        while(v!=S){
            int u=parent[v];
            cap[u][v]-=aug;
            cap[v][u]+=aug;
            v=u;
        }
        flow += aug;
    }
    printf("%lld\n", flow);
    return 0;
}
