#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct Query { int l, r, id; };
struct Change { int node; ll oldSum, oldLazy; };
static vector<ll> seg, lazy;
static vector<Change> hist;
static int N;
static ll arr[100005];
static void build(int node,int l,int r){
    lazy[node]=0;
    if(l==r){ seg[node]=arr[l]; return; }
    int mid=(l+r)>>1;
    build(node<<1,l,mid);
    build(node<<1|1,mid+1,r);
    seg[node]=seg[node<<1]+seg[node<<1|1];
}
static inline void modify(int node, ll newSum, ll newLazy){
    hist.push_back({node, seg[node], lazy[node]});
    seg[node]=newSum; lazy[node]=newLazy;
}
static void update(int node,int l,int r,int ql,int qr,ll d){
    if(ql<=l && r<=qr){
        modify(node, seg[node] + d*(ll)(r-l+1), lazy[node] + d);
        return;
    }
    int mid=(l+r)>>1;
    if(ql<=mid) update(node<<1,l,mid,ql,qr,d);
    if(qr>mid) update(node<<1|1,mid+1,r,ql,qr,d);
    modify(node, seg[node<<1]+seg[node<<1|1]+lazy[node]*(ll)(r-l+1), lazy[node]);
}
static ll query(int node,int l,int r,int ql,int qr,ll acc){
    if(ql<=l && r<=qr){
        return seg[node] + acc*(ll)(r-l+1);
    }
    acc += lazy[node];
    int mid=(l+r)>>1;
    ll res=0;
    if(ql<=mid) res += query(node<<1,l,mid,ql,qr,acc);
    if(qr>mid) res += query(node<<1|1,mid+1,r,ql,qr,acc);
    return res;
}
int main(){
    if(scanf("%d",&N)!=1) return 0;
    int M; scanf("%d",&M);
    for(int i=1;i<=N;i++) scanf("%lld",&arr[i]);
    vector<int> verL, verR; vector<ll> verD;
    vector<vector<int>> children(1);
    verL.push_back(0); verR.push_back(0); verD.push_back(0);
    vector<vector<Query>> qs(1);
    vector<int> verByTime(M+2, 0);
    vector<ll> answers;
    int curTime=0, curVer=0;
    char op[4];
    for(int i=0;i<M;i++){
        scanf("%s",op);
        if(op[0]=='C'){
            int l,r; ll d; scanf("%d %d %lld",&l,&r,&d);
            int nv = (int)children.size();
            children.push_back({});
            verL.push_back(l); verR.push_back(r); verD.push_back(d);
            qs.push_back({});
            children[curVer].push_back(nv);
            curTime++;
            verByTime[curTime]=nv;
            curVer=nv;
        } else if(op[0]=='Q'){
            int l,r; scanf("%d %d",&l,&r);
            int id=(int)answers.size(); answers.push_back(0);
            qs[curVer].push_back({l,r,id});
        } else if(op[0]=='H'){
            int l,r,t; scanf("%d %d %d",&l,&r,&t);
            int id=(int)answers.size(); answers.push_back(0);
            qs[verByTime[t]].push_back({l,r,id});
        } else if(op[0]=='B'){
            int t; scanf("%d",&t);
            curTime=t;
            curVer=verByTime[t];
        }
    }
    int nodes = 4*N+5;
    seg.assign(nodes,0); lazy.assign(nodes,0);
    build(1,1,N);
    hist.reserve((size_t)M*40);
    struct Event { int v; bool exit; size_t cp; };
    vector<Event> st;
    st.reserve((size_t)children.size()*2);
    st.push_back({0,false,0});
    while(!st.empty()){
        Event ev=st.back(); st.pop_back();
        if(ev.exit){
            while(hist.size()>ev.cp){
                Change c=hist.back(); hist.pop_back();
                seg[c.node]=c.oldSum; lazy[c.node]=c.oldLazy;
            }
            continue;
        }
        int v=ev.v;
        size_t cp=hist.size();
        if(v!=0) update(1,1,N,verL[v],verR[v],verD[v]);
        for(auto &q: qs[v]){
            answers[q.id]=query(1,1,N,q.l,q.r,0);
        }
        st.push_back({v,true,cp});
        auto &ch=children[v];
        for(int i=(int)ch.size()-1;i>=0;i--) st.push_back({ch[i],false,0});
    }
    for(size_t i=0;i<answers.size();i++) printf("%lld\n", answers[i]);
    return 0;
}
