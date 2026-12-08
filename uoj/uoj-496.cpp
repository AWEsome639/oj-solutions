#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cassert>
#include <vector>
#include <algorithm>
#include <utility>

static int n, m;
static std::vector<int> eu, ev, third;
static std::vector<int> astart, adjv, adje;
static std::vector<unsigned int> stt; // 32-state mask: idx = e*8 + d*2 + (c-1)

static inline int sidx(int e,int d,int c){ return e*8 + d*2 + (c-1); }
static inline int enc(int e,int d,int c){ return 1<<sidx(e,d,c); }
static inline int hasBit(unsigned int mask,int e,int d,int c){ return (mask>>sidx(e,d,c))&1; }

static int findEdge(int a,int b){
    int lo=astart[a], hi=astart[a+1];
    while(lo<hi){ int mid=(lo+hi)>>1; if(adjv[mid]<b) lo=mid+1; else hi=mid; }
    if(lo<astart[a+1] && adjv[lo]==b) return adje[lo];
    return -1;
}

static inline void combine(unsigned int m1, unsigned int m2, unsigned int &res){
    for(int L1=0;L1<4;L1++)for(int R1=0;R1<4;R1++)for(int c1=1;c1<=2;c1++){
        if(!hasBit(m1,L1,R1,c1)) continue;
        for(int L2=0;L2<4;L2++)for(int R2=0;R2<4;R2++)for(int c2=1;c2<=2;c2++){
            if(!hasBit(m2,L2,R2,c2)) continue;
            if(R1+L2==2) continue;
            int c0=c1+c2-1;
            if(c0<=2) res |= enc(L1,R2,c0);
            if(c0==2) res |= enc(std::min(3,L1+1),std::min(3,R2+1),1);
        }
    }
}

int main(){
    if(scanf("%d",&n)!=1) return 1;
    if(n<3 || n>500000){ fprintf(stderr,"input out of bounds\n"); abort(); }
    int m0=2*n-3;
    eu.reserve(m0); ev.reserve(m0);
    for(int i=0;i<n-3;i++){
        int a,b; if(scanf("%d %d",&a,&b)!=2){ fprintf(stderr,"input truncated\n"); abort(); }
        if(a<1||a>n||b<1||b>n||a==b){ fprintf(stderr,"bad edge\n"); abort(); }
        if(a>b) std::swap(a,b);
        eu.push_back(a); ev.push_back(b);
    }
    for(int i=1;i<=n;i++){
        int a=i,b=(i%n)+1; if(a>b) std::swap(a,b);
        eu.push_back(a); ev.push_back(b);
    }
    m=(int)eu.size();
    std::vector<int> deg(n+1,0);
    for(int e=0;e<m;e++){ deg[eu[e]]++; deg[ev[e]]++; }
    astart.assign(n+2,0);
    for(int v=1;v<=n;v++) astart[v+1]=astart[v]+deg[v];
    adjv.resize(2*m); adje.resize(2*m);
    std::vector<int> fill(astart.begin(),astart.end());
    for(int e=0;e<m;e++){
        int p=fill[eu[e]]++; adjv[p]=ev[e]; adje[p]=e;
        p=fill[ev[e]]++; adjv[p]=eu[e]; adje[p]=e;
    }
    std::vector<std::pair<int,int>> tmp;
    for(int v=1;v<=n;v++){
        int L=astart[v], R=astart[v+1];
        if(R-L<2) continue;
        tmp.clear();
        for(int p=L;p<R;p++) tmp.push_back({adjv[p],adje[p]});
        std::sort(tmp.begin(),tmp.end());
        for(int p=L;p<R;p++){ adjv[p]=tmp[p-L].first; adje[p]=tmp[p-L].second; }
    }
    third.assign(m,-1);
    for(int e=0;e<m;e++){
        int a=eu[e], b=ev[e];
        if(b==a+1) continue;
        int p = (int)(std::lower_bound(adjv.begin()+astart[a], adjv.begin()+astart[a+1], b) - adjv.begin());
        int cand[2]; int cc=0;
        if(p>astart[a]) cand[cc++]=adjv[p-1];
        if(p+1<astart[a+1]) cand[cc++]=adjv[p+1];
        for(int t=0;t<cc;t++){
            int y=cand[t];
            if(y>a && y<b && findEdge(y,b)>=0){ third[e]=y; break; }
        }
    }
    std::vector<int> cnt(n+1,0);
    for(int e=0;e<m;e++) cnt[ev[e]-eu[e]]++;
    std::vector<int> pos(n+2,0);
    for(int L=1;L<=n;L++) pos[L+1]=pos[L]+cnt[L];
    std::vector<int> order(m);
    for(int e=0;e<m;e++){ int L=ev[e]-eu[e]; order[pos[L]++]=e; }
    stt.assign(m,0);
    for(int idx=0;idx<m;idx++){
        int e=order[idx]; int a=eu[e], b=ev[e];
        if(b==a+1){ stt[e]= (unsigned)(enc(0,0,2)|enc(1,1,1)); continue; }
        int x=third[e];
        int e1=findEdge(a,x), e2=findEdge(x,b);
        if(e1<0||e2<0){ /* should not happen */ }
        unsigned int mask=0;
        combine(stt[e1], stt[e2], mask);
        stt[e]=mask;
    }
    int e0=findEdge(1,n);
    int D1=-1,D2=-1;
    for(int d1=0;d1<4 && D1<0;d1++)for(int d2=0;d2<4;d2++)
        if(d1!=2 && d2!=2 && hasBit(stt[e0],d1,d2,1)){ D1=d1; D2=d2; }
    if(D1<0){ printf("-1\n"); return 0; }
    struct Item{int e,d1,d2,c;};
    std::vector<Item> stk; stk.push_back({e0,D1,D2,1});
    std::vector<std::pair<int,int>> out;
    while(!stk.empty()){
        Item it=stk.back(); stk.pop_back();
        int e=it.e, a=eu[e], b=ev[e];
        if(b==a+1){
            if(it.c==1) out.push_back({a,b});
            continue;
        }
        int x=third[e];
        int e1=findEdge(a,x), e2=findEdge(x,b);
        int found=0;
        for(int La=0;La<4&&!found;La++)for(int Rx=0;Rx<4&&!found;Rx++)for(int c1=1;c1<=2&&!found;c1++){
            if(!hasBit(stt[e1],La,Rx,c1)) continue;
            for(int Lx=0;Lx<4&&!found;Lx++)for(int Rb=0;Rb<4&&!found;Rb++)for(int c2=1;c2<=2&&!found;c2++){
                if(!hasBit(stt[e2],Lx,Rb,c2)) continue;
                if(Rx+Lx==2) continue;
                int c0=c1+c2-1;
                if(c0<=2 && La==it.d1 && Rb==it.d2 && c0==it.c){
                    stk.push_back({e1,La,Rx,c1}); stk.push_back({e2,Lx,Rb,c2}); found=1;
                }
            }
        }
        if(!found){
            for(int La=0;La<4&&!found;La++)for(int Rx=0;Rx<4&&!found;Rx++)for(int c1=1;c1<=2&&!found;c1++){
                if(!hasBit(stt[e1],La,Rx,c1)) continue;
                for(int Lx=0;Lx<4&&!found;Lx++)for(int Rb=0;Rb<4&&!found;Rb++)for(int c2=1;c2<=2&&!found;c2++){
                    if(!hasBit(stt[e2],Lx,Rb,c2)) continue;
                    if(Rx+Lx==2) continue;
                    int c0=c1+c2-1;
                    if(c0==2 && std::min(3,La+1)==it.d1 && std::min(3,Rb+1)==it.d2 && it.c==1){
                        out.push_back({a,b});
                        stk.push_back({e1,La,Rx,c1}); stk.push_back({e2,Lx,Rb,c2}); found=1;
                    }
                }
            }
        }
        if(!found){ fprintf(stderr,"backtrack fail %d %d\n",a,b); return 1; }
    }
    if((int)out.size()!=n-1){ fprintf(stderr,"SIZE %d != %d\n",(int)out.size(),n-1); return 1; }
    for(auto&e:out) printf("%d %d\n",e.first,e.second);
    return 0;
}
