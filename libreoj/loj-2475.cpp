#include <bits/stdc++.h>
using namespace std;
static const int MOD = 998244353;
static const int G = 3;
int modpow(long long a,long long e){ long long r=1; while(e){ if(e&1) r=r*a%MOD; a=a*a%MOD; e>>=1; } return (int)r; }
void ntt(vector<int>& a,bool inv){
    int n=(int)a.size();
    for(int i=1,j=0;i<n;i++){
        int bit=n>>1;
        for(; j&bit; bit>>=1) j^=bit;
        j^=bit;
        if(i<j) swap(a[i],a[j]);
    }
    for(int len=2;len<=n;len<<=1){
        int wlen=modpow(G,(MOD-1)/len);
        if(inv) wlen=modpow(wlen,MOD-2);
        int half=len>>1;
        for(int i=0;i<n;i+=len){
            long long w=1;
            for(int j=0;j<half;j++){
                int u=a[i+j];
                int v=(int)((long long)a[i+j+half]*w%MOD);
                int x=u+v; if(x>=MOD)x-=MOD;
                int y=u-v; if(y<0)y+=MOD;
                a[i+j]=x; a[i+j+half]=y;
                w=w*wlen%MOD;
            }
        }
    }
    if(inv){
        int invn=modpow(n,MOD-2);
        for(int &x:a) x=(int)((long long)x*invn%MOD);
    }
}
vector<int> mulPoly(const vector<int>& a,const vector<int>& b){
    if(a.empty()||b.empty()) return vector<int>();
    int n=(int)a.size(), m=(int)b.size();
    if((long long)n*m<=4096){
        vector<int> c(n+m-1,0);
        for(int i=0;i<n;i++) if(a[i]){
            long long ai=a[i];
            for(int j=0;j<m;j++){
                c[i+j]=(int)((c[i+j]+ai*b[j])%MOD);
            }
        }
        return c;
    }
    int need=n+m-1, sz=1;
    while(sz<need) sz<<=1;
    vector<int> fa(sz,0), fb(sz,0);
    memcpy(fa.data(),a.data(),n*sizeof(int));
    memcpy(fb.data(),b.data(),m*sizeof(int));
    ntt(fa,false); ntt(fb,false);
    for(int i=0;i<sz;i++) fa[i]=(int)((long long)fa[i]*fb[i]%MOD);
    ntt(fa,true);
    fa.resize(need);
    return fa;
}
// out[i] = sum_k a[i+k]*b[k], i=0..outSize-1
vector<int> correlate(const vector<int>& a,const vector<int>& b,int outSize){
    int m=(int)b.size();
    if((long long)outSize*m<=4096){
        vector<int> out(outSize,0);
        for(int i=0;i<outSize;i++){
            long long s=0;
            for(int k=0;k<m;k++){ s += (long long)a[i+k]*b[k] % MOD; if(s >= (1LL<<62)) s %= MOD; }
            out[i]=(int)(s%MOD);
        }
        return out;
    }
    vector<int> br(b.rbegin(),b.rend());
    vector<int> c=mulPoly(a,br);
    vector<int> out(outSize);
    int off=m-1;
    for(int i=0;i<outSize;i++) out[i]=c[i+off];
    return out;
}
struct Edge { int to; long long w; int id; };
struct Cycle {
    int top;
    vector<int> mem;
    long long backW;
    long long L;
    long long excl;
};
int n,m;
vector<vector<Edge>> adj;
vector<Cycle> cycles;
vector<vector<int>> childCycles;
vector<int> edgeInCycle;
vector<long long> factv;
vector<int> Ls, exclTmp;
vector<vector<int>> ptree;
void buildTree(int node,int l,int r){
    if(l==r){ ptree[node].assign(2,0); ptree[node][0]=1; ptree[node][1]=Ls[l]; return; }
    int mid=(l+r)>>1;
    buildTree(node<<1,l,mid);
    buildTree(node<<1|1,mid+1,r);
    ptree[node]=mulPoly(ptree[node<<1],ptree[node<<1|1]);
}
void propagate(int node,int l,int r,const vector<int>& corr){
    if(l==r){ exclTmp[l]=corr[0]; return; }
    int mid=(l+r)>>1;
    int nl=mid-l+1, nr=r-mid;
    vector<int> cl=correlate(corr,ptree[node<<1|1],nl);
    propagate(node<<1,l,mid,cl);
    vector<int> cr=correlate(corr,ptree[node<<1],nr);
    propagate(node<<1|1,mid+1,r,cr);
}
int main(){
    if(scanf("%d %d",&n,&m)!=2) return 0;
    adj.assign(n+1,{});
    for(int i=0;i<m;i++){
        int x,y; long long w;
        scanf("%d %d %lld",&x,&y,&w);
        w%=MOD;
        adj[x].push_back({y,w,i});
        adj[y].push_back({x,w,i});
    }
    vector<int> par(n+1,0), depth(n+1,0), parEdge(n+1,-1), it(n+1,0);
    vector<long long> pw(n+1,1);
    vector<char> vis(n+1,0);
    vector<int> post;
    childCycles.assign(n+1,{});
    edgeInCycle.assign(n+1,0);
    {
        vector<int> st;
        vis[1]=1; st.push_back(1);
        while(!st.empty()){
            int u=st.back();
            if(it[u]<(int)adj[u].size()){
                Edge e=adj[u][it[u]++];
                int v=e.to;
                if(e.id==parEdge[u]) continue;
                if(!vis[v]){
                    par[v]=u; pw[v]=e.w; parEdge[v]=e.id;
                    depth[v]=depth[u]+1; vis[v]=1; st.push_back(v);
                }else if(vis[v]==1 && depth[v]<depth[u]){
                    Cycle c; c.top=v; c.backW=e.w; c.L=0; c.excl=0;
                    int cur=u;
                    while(true){
                        c.mem.push_back(cur);
                        if(cur==v) break;
                        cur=par[cur];
                    }
                    reverse(c.mem.begin(),c.mem.end());
                    int t=(int)c.mem.size()-1;
                    for(int i=1;i<=t;i++) edgeInCycle[c.mem[i]]=1;
                    childCycles[v].push_back((int)cycles.size());
                    cycles.push_back(c);
                }
            }else{
                vis[u]=2; post.push_back(u); st.pop_back();
            }
        }
    }
    factv.assign(n+1,1);
    for(int i=1;i<=n;i++) factv[i]=factv[i-1]*i%MOD;
    vector<long long> D(n+1,1);
    for(int v:post){
        int k=(int)childCycles[v].size();
        if(k==0){ D[v]=1; continue; }
        Ls.assign(k,0);
        for(int i=0;i<k;i++){
            Cycle &c=cycles[childCycles[v][i]];
            int t=(int)c.mem.size()-1;
            long long P=c.backW, prodD=1;
            for(int j=1;j<=t;j++){
                P=P*pw[c.mem[j]]%MOD;
                prodD=prodD*D[c.mem[j]]%MOD;
            }
            c.L=(2*P%MOD)*prodD%MOD;
            Ls[i]=(int)c.L;
        }
        if(k==1){
            D[v]=(1+Ls[0])%MOD;
            cycles[childCycles[v][0]].excl=1;
            continue;
        }
        if(k==2){
            D[v]=(1+Ls[0]+Ls[1]+2LL*Ls[0]%MOD*Ls[1])%MOD;
            cycles[childCycles[v][0]].excl=(1+Ls[1])%MOD;
            cycles[childCycles[v][1]].excl=(1+Ls[0])%MOD;
            continue;
        }
        ptree.assign(4*k+4,{});
        buildTree(1,0,k-1);
        const vector<int> &rootp=ptree[1];
        long long dv=0;
        for(int i=0;i<=k;i++) dv=(dv+factv[i]*rootp[i])%MOD;
        D[v]=dv;
        exclTmp.assign(k,0);
        vector<int> corr(k);
        for(int i=0;i<k;i++) corr[i]=(int)factv[i];
        propagate(1,0,k-1,corr);
        for(int i=0;i<k;i++) cycles[childCycles[v][i]].excl=exclTmp[i];
    }
    vector<long long> A(n+1,0), Ans(n+1,0);
    A[1]=1; Ans[1]=A[1]*D[1]%MOD;
    vector<int> q; q.push_back(1);
    for(int head=0;head<(int)q.size();head++){
        int v=q[head];
        for(int cid:childCycles[v]){
            Cycle &c=cycles[cid];
            long long S=A[v]*(c.excl%MOD)%MOD;
            int t=(int)c.mem.size()-1;
            vector<long long> A1(t+1,1), HP(t+1,1);
            for(int j=1;j<=t;j++){
                A1[j]=A1[j-1]*pw[c.mem[j]]%MOD;
                HP[j]=HP[j-1]*D[c.mem[j]]%MOD;
            }
            vector<long long> A2(t+2,1), HS(t+2,1);
            for(int j=t;j>=1;j--){
                A2[j]=A2[j+1]*pw[c.mem[j]]%MOD;
                HS[j]=HS[j+1]*D[c.mem[j]]%MOD;
            }
            for(int j=1;j<=t;j++){
                long long arc1=A1[j]*HP[j-1]%MOD;
                long long arc2=c.backW*A2[j+1]%MOD*HS[j+1]%MOD;
                A[c.mem[j]]=S*((arc1+arc2)%MOD)%MOD;
                Ans[c.mem[j]]=A[c.mem[j]]*D[c.mem[j]]%MOD;
                q.push_back(c.mem[j]);
            }
        }
        for(Edge e:adj[v]){
            int u=e.to;
            if(par[u]!=v) continue;
            if(edgeInCycle[u]) continue;
            A[u]=Ans[v]*e.w%MOD;
            Ans[u]=A[u]*D[u]%MOD;
            q.push_back(u);
        }
    }
    for(int i=1;i<=n;i++) printf("%lld\n",Ans[i]);
    return 0;
}
