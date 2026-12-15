#include <bits/stdc++.h>
using namespace std;

int main(){
    int K;
    if(scanf("%d",&K)!=1) return 0;
    static char sbuf[200005];
    scanf("%s", sbuf);
    string s(sbuf);
    int n = (int)s.size();
    int np;
    scanf("%d",&np);
    vector<string> pats(np);
    for(int i=0;i<np;i++){
        scanf("%s", sbuf);
        pats[i]=sbuf;
    }
    vector<long long> ans(np,0);
    vector<char> eligible(np,0);
    long long totalLen=0;
    bool used[128]={0};
    for(int i=0;i<np;i++){
        int m=(int)pats[i].size();
        if(m>n){ ans[i]=0; }
        else if(m<=K){ ans[i]=n-m+1; }
        else {
            eligible[i]=1;
            totalLen += m;
            for(size_t j=0;j<pats[i].size();j++) used[(unsigned char)pats[i][j]]=1;
        }
    }
    if(totalLen==0){
        for(int i=0;i<np;i++) printf("%lld\n",ans[i]);
        return 0;
    }
    int cmap[128];
    for(int i=0;i<128;i++) cmap[i]=-1;
    int AL=0;
    for(int c=0;c<128;c++) if(used[c]) cmap[c]=AL++;
    long long maxNodesLL = 2*totalLen + 1;
    int maxNodes = (int)maxNodesLL;
    vector<int> go((size_t)maxNodes * AL, 0);
    int nodes = 1;
    for(int i=0;i<np;i++) if(eligible[i]){
        const string &p=pats[i];
        int u=0;
        for(size_t j=0;j<p.size();j++){
            int c=cmap[(unsigned char)p[j]];
            int &nx=go[(size_t)u*AL+c];
            if(!nx){ nx=nodes++; }
            u=nx;
        }
        u=0;
        for(int j=(int)p.size()-1;j>=0;j--){
            int c=cmap[(unsigned char)p[j]];
            int &nx=go[(size_t)u*AL+c];
            if(!nx){ nx=nodes++; }
            u=nx;
        }
    }
    vector<int> fail(nodes,0);
    vector<int> bfs(nodes);
    int bh=0, bt=0;
    for(int c=0;c<AL;c++){
        int v=go[c];
        if(v){ fail[v]=0; bfs[bt++]=v; }
    }
    while(bh<bt){
        int u=bfs[bh++];
        int f=fail[u];
        size_t ub=(size_t)u*AL, fb=(size_t)f*AL;
        for(int c=0;c<AL;c++){
            int v=go[ub+c];
            if(v){ fail[v]=go[fb+c]; bfs[bt++]=v; }
            else go[ub+c]=go[fb+c];
        }
    }
    // fail tree adjacency
    vector<int> fhead(nodes,-1), fto(nodes-1), fnxt(nodes-1);
    int fe=0;
    for(int v=1;v<nodes;v++){
        int f=fail[v];
        fto[fe]=v; fnxt[fe]=fhead[f]; fhead[f]=fe; fe++;
    }
    // euler tour of fail tree
    vector<int> tin(nodes), tout(nodes);
    vector<int> stNode(nodes), stEdge(nodes);
    int timer=1;
    int sp=0;
    tin[0]=1;
    stNode[0]=0; stEdge[0]=fhead[0];
    while(sp>=0){
        int u=stNode[sp];
        int e=stEdge[sp];
        if(e!=-1){
            stEdge[sp]=fnxt[e];
            int v=fto[e];
            tin[v]=++timer;
            ++sp;
            stNode[sp]=v; stEdge[sp]=fhead[v];
        } else {
            tout[u]=timer;
            --sp;
        }
    }
    // forward / reverse text states
    vector<int> sF(n+1,0), sR(n+1,0);
    {
        int u=0;
        for(int i=0;i<n;i++){
            int c=cmap[(unsigned char)s[i]];
            if(c<0) u=0; else u=go[(size_t)u*AL+c];
            sF[i+1]=u;
        }
        u=0;
        for(int i=0;i<n;i++){
            int c=cmap[(unsigned char)s[n-1-i]];
            if(c<0) u=0; else u=go[(size_t)u*AL+c];
            sR[i+1]=u;
        }
    }
    // queries arrays, split into plus and minus lists
    long long QcntLL=0;
    for(int i=0;i<np;i++) if(eligible[i]){
        int m=(int)pats[i].size(); int q=m-K;
        QcntLL += 2LL*q+1;
    }
    int Qmax=(int)QcntLL;
    vector<int> qheadP(nodes,-1), qheadM(nodes,-1);
    vector<int> qnxt(Qmax), qR(Qmax), qPid(Qmax);
    int qc=0;
    vector<int> pref, revp;
    for(int i=0;i<np;i++) if(eligible[i]){
        const string &p=pats[i];
        int m=(int)p.size(); int q=m-K;
        pref.resize(m+1); revp.resize(m+1);
        int u=0;
        pref[0]=0;
        for(int l=1;l<=m;l++){
            int c=cmap[(unsigned char)p[l-1]];
            u=go[(size_t)u*AL+c];
            pref[l]=u;
        }
        u=0; revp[0]=0;
        for(int t=1;t<=m;t++){
            int c=cmap[(unsigned char)p[m-t]];
            u=go[(size_t)u*AL+c];
            revp[t]=u;
        }
        for(int l=0;l<=q;l++){
            int A=pref[l], R=revp[q-l];
            qR[qc]=R; qPid[qc]=i;
            qnxt[qc]=qheadP[A]; qheadP[A]=qc++;
        }
        for(int r=1;r<=q;r++){
            int A=pref[r], R=revp[q-r+1];
            qR[qc]=R; qPid[qc]=i;
            qnxt[qc]=qheadM[A]; qheadM[A]=qc++;
        }
    }
    // BIT and two passes
    vector<int> bit(nodes+2,0);
    vector<int> phead(nodes,-1);
    vector<int> pnxt(n+2), py(n+2);
    vector<int> stack2;
    stack2.reserve(2*nodes);
    int bsz = nodes + 1;
    auto bitAdd = [&](int pos){
        for(int N=bsz; pos<=N; pos += pos & -pos) bit[pos]++;
    };
    auto bitSum = [&](int pos){
        int r=0;
        for(; pos>0; pos -= pos & -pos) r += bit[pos];
        return r;
    };
    auto process = [&](int maxb, const vector<int> &qhead, int coef){
        fill(bit.begin(), bit.end(), 0);
        fill(phead.begin(), phead.end(), -1);
        int pc=0;
        int lo=max(0, maxb-n), hi=min(n, maxb);
        for(int b=lo;b<=hi;b++){
            int X=sF[b];
            int Y=sR[maxb-b];
            pnxt[pc]=phead[X];
            py[pc]=tin[Y];
            phead[X]=pc++;
        }
        stack2.clear();
        stack2.push_back(0);
        while(!stack2.empty()){
            int code=stack2.back(); stack2.pop_back();
            if(code>=0){
                int u=code;
                for(int qi=qhead[u]; qi!=-1; qi=qnxt[qi]){
                    int R=qR[qi];
                    int sum = bitSum(tout[R]) - bitSum(tin[R]-1);
                    ans[qPid[qi]] -= (long long)coef*sum;
                }
                stack2.push_back(~u);
                for(int e=fhead[u]; e!=-1; e=fnxt[e]){
                    stack2.push_back(fto[e]);
                }
            } else {
                int u=~code;
                for(int pi=phead[u]; pi!=-1; pi=pnxt[pi]){
                    bitAdd(py[pi]);
                }
                for(int qi=qhead[u]; qi!=-1; qi=qnxt[qi]){
                    int R=qR[qi];
                    int sum = bitSum(tout[R]) - bitSum(tin[R]-1);
                    ans[qPid[qi]] += (long long)coef*sum;
                }
            }
        }
    };
    process(n-K, qheadP, 1);
    process(n-K+1, qheadM, -1);
    for(int i=0;i<np;i++) printf("%lld\n",ans[i]);
    return 0;
}
