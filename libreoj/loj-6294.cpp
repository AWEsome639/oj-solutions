#include <bits/stdc++.h>
using namespace std;
const int MAXW=100000;
int N,L,R;
int A,B;
vector<pair<int,int>> edges;
vector<int> comp; // 0 A, 1 B
int par[100005], sz[100005];
int mark[100005];

int find(int x){ while(par[x]!=x){par[x]=par[par[x]];x=par[x];} return x; }

int main(){
    scanf("%d%d%d",&N,&L,&R);
    scanf("%d%d",&A,&B);
    vector<tuple<int,int,int>> known;
    vector<vector<int>> adj(N+1);
    for(int i=0;i<N-2;i++){
        int u,v,w; scanf("%d%d%d",&u,&v,&w);
        known.push_back({u,v,w});
        adj[u].push_back(v); adj[v].push_back(u);
    }
    comp.assign(N+1,-1);
    // BFS from A
    queue<int> q; q.push(A); comp[A]=0;
    while(!q.empty()){int u=q.front();q.pop();for(int v:adj[u]) if(comp[v]<0){comp[v]=0;q.push(v);}}
    q.push(B); comp[B]=1;
    while(!q.empty()){int u=q.front();q.pop();for(int v:adj[u]) if(comp[v]<0){comp[v]=1;q.push(v);}}
    for(int i=1;i<=N;i++) if(comp[i]<0) comp[i]=0;

    vector<int> mu(MAXW+1,1);
    vector<int> prime; vector<bool> compP(MAXW+1,false);
    for(int i=2;i<=MAXW;i++){
        if(!compP[i]){prime.push_back(i);mu[i]=-1;}
        for(int p:prime){
            if(i*p>MAXW) break;
            compP[i*p]=true;
            if(i%p==0){mu[i*p]=0;break;}
            else mu[i*p]=-mu[i];
        }
    }

    vector<vector<pair<int,int>>> divEdges(MAXW+1);
    for(auto&e:known){
        int u=get<0>(e),v=get<1>(e),w=get<2>(e);
        for(int d=1;d*d<=w;d++) if(w%d==0){
            divEdges[d].push_back({u,v});
            if(d*d!=w) divEdges[w/d].push_back({u,v});
        }
    }

    vector<long long> cross(MAXW+1,0);
    long long C=0;
    vector<int> touched;
    for(int d=1;d<=MAXW;d++){
        touched.clear();
        for(auto&e:divEdges[d]){
            int u=e.first,v=e.second;
            if(mark[u]!=d){mark[u]=d;par[u]=u;sz[u]=1;touched.push_back(u);}
            if(mark[v]!=d){mark[v]=d;par[v]=v;sz[v]=1;touched.push_back(v);}
            u=find(u);v=find(v);
            if(u!=v){ if(sz[u]<sz[v])swap(u,v); par[v]=u;sz[u]+=sz[v];}
        }
        // make sure endpoints A,B marked
        if(mark[A]!=d){mark[A]=d;par[A]=A;sz[A]=1;touched.push_back(A);}
        if(mark[B]!=d){mark[B]=d;par[B]=B;sz[B]=1;touched.push_back(B);}
        // group by root
        map<int,array<long long,2>> mp;
        for(int x:touched){
            int r=find(x);
            mp[r][comp[x]]++;
        }
        long long fA=0,fB=0;
        for(auto&kv:mp){
            long long a=kv.second[0],b=kv.second[1];
            fA+=a*(a-1)/2; fB+=b*(b-1)/2;
        }
        C+=(long long)mu[d]*(fA+fB);
        int ra=find(A), rb=find(B);
        long long alpha=mp[ra][0], beta=mp[rb][1];
        cross[d]=(long long)mu[d]*alpha*beta;
    }
    for(int w=L;w<=R;w++){
        long long ans=C;
        for(int d=1;d*d<=w;d++) if(w%d==0){
            ans+=cross[d];
            if(d*d!=w) ans+=cross[w/d];
        }
        printf("%lld\n",ans);
    }
    return 0;
}
// Time: O(N + E * divisors * alpha), Memory: O(N+E divisors)
