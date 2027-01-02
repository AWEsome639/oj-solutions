#include <cstdio>
#include <vector>
#include <queue>
typedef long long ll;
int main(){
    int N, M;
    if(scanf("%d %d",&N,&M)!=2) return 0;
    std::vector<int> eu(M), ev(M), ec(M);
    std::vector<int> head(N+1, -1), nxt(2*M), to(2*M), lab(2*M);
    int cnt = 0;
    for(int i=0;i<M;i++){
        int u,v,c; scanf("%d %d %d",&u,&v,&c);
        eu[i]=u; ev[i]=v; ec[i]=c;
        to[cnt]=v; lab[cnt]=c; nxt[cnt]=head[u]; head[u]=cnt; cnt++;
        to[cnt]=u; lab[cnt]=c; nxt[cnt]=head[v]; head[v]=cnt; cnt++;
    }
    std::vector<int> val(N+1, 0);
    val[1] = 1;
    std::vector<int> q; q.push_back(1);
    for(size_t qi=0; qi<q.size(); qi++){
        int u = q[qi];
        for(int e=head[u]; e!=-1; e=nxt[e]){
            int v = to[e];
            if(val[v]) continue;
            int c = lab[e];
            if(val[u]==c) val[v] = (c % N) + 1;
            else val[v] = c;
            q.push_back(v);
        }
    }
    for(int i=1;i<=N;i++) printf("%d\n", val[i]?val[i]:1);
    return 0;
}
