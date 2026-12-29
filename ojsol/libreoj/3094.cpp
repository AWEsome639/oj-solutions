#include <bits/stdc++.h>
using namespace std;

int N, M, SH;
const int MAXT = 600000;
int mn[MAXT*4], cnt[MAXT*4], val[MAXT*4], tag[MAXT*4];

void build(int o,int l,int r){
    mn[o]=tag[o]=0; cnt[o]=val[o]=r-l+1;
    if(l==r) return;
    int mid=(l+r)>>1;
    build(o<<1,l,mid); build(o<<1|1,mid+1,r);
}
void apply(int o,int d){ tag[o]+=d; mn[o]+=d; val[o]=mn[o]?0:cnt[o]; }
void push(int o){ if(tag[o]){ apply(o<<1,tag[o]); apply(o<<1|1,tag[o]); tag[o]=0; } }
void pull(int o){
    if(mn[o<<1]<mn[o<<1|1]){ mn[o]=mn[o<<1]; cnt[o]=cnt[o<<1]; }
    else if(mn[o<<1|1]<mn[o<<1]){ mn[o]=mn[o<<1|1]; cnt[o]=cnt[o<<1|1]; }
    else { mn[o]=mn[o<<1]; cnt[o]=cnt[o<<1]+cnt[o<<1|1]; }
    val[o]=val[o<<1]+val[o<<1|1];
}
void modify(int o,int l,int r,int ql,int qr,int d){
    if(ql<=l&&r<=qr){ apply(o,d); return; }
    push(o); int mid=(l+r)>>1;
    if(ql<=mid) modify(o<<1,l,mid,ql,qr,d);
    if(qr>mid) modify(o<<1|1,mid+1,r,ql,qr,d);
    pull(o);
}
int query(int o,int l,int r,int ql,int qr){
    if(ql<=l&&r<=qr) return val[o];
    push(o); int mid=(l+r)>>1, res=0;
    if(ql<=mid) res+=query(o<<1,l,mid,ql,qr);
    if(qr>mid) res+=query(o<<1|1,mid+1,r,ql,qr);
    return res;
}

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    cin>>N>>M;
    SH=N+M;
    int T=(N+M)<<1;
    build(1,1,T);
    vector<int> b(2*(N+M)+5,0);
    vector<int> a(N+1);
    for(int i=1;i<=N;++i){ cin>>a[i]; b[a[i]+SH]++; }
    for(int v=1;v<=N;++v){
        int c=b[v+SH];
        if(c) modify(1,1,T,v-c+1+SH,v+SH,1);
    }
    int offset=0;
    for(int op=0;op<M;++op){
        int p,x; cin>>p>>x;
        if(p){
            int old=a[p];
            if(old-offset<=N){
                int c=b[old+SH];
                modify(1,1,T,old-c+1+SH,old-c+1+SH,-1);  // left endpoint uncovers one
            }
            b[old+SH]--;
            int nw=x+offset;
            b[nw+SH]++;
            if(nw-offset<=N){
                int c=b[nw+SH];
                modify(1,1,T,nw-c+1+SH,nw-c+1+SH,+1);  // new left endpoint covers one
            }
            a[p]=nw;
        } else {
            if(x>0 && b[N+offset+SH]){
                int c=b[N+offset+SH];
                modify(1,1,T,N+offset-c+1+SH,N+offset+SH,-1);
            }
            offset-=x;
            if(x<0 && b[N+offset+SH]){
                int c=b[N+offset+SH];
                modify(1,1,T,N+offset-c+1+SH,N+offset+SH,1);
            }
        }
        cout<<query(1,1,T,offset+1+SH,offset+N+SH)<<'\n';
    }
    return 0;
}
