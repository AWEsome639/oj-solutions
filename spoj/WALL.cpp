#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
struct Pt { ll x,y; };
static ll cross(const Pt&a,const Pt&b,const Pt&c){
    return (b.x-a.x)*(c.y-a.y) - (b.y-a.y)*(c.x-a.x);
}
static bool onSeg(const Pt&a,const Pt&b,const Pt&p){
    if(cross(a,b,p)!=0) return false;
    return min(a.x,b.x)<=p.x && p.x<=max(a.x,b.x) && min(a.y,b.y)<=p.y && p.y<=max(a.y,b.y);
}
static bool segInter(const Pt&a,const Pt&b,const Pt&c,const Pt&d){
    ll c1=cross(a,b,c), c2=cross(a,b,d), c3=cross(c,d,a), c4=cross(c,d,b);
    if(((c1>0&&c2<0)||(c1<0&&c2>0)) && ((c3>0&&c4<0)||(c3<0&&c4>0))) return true;
    if(c1==0 && onSeg(a,b,c)) return true;
    if(c2==0 && onSeg(a,b,d)) return true;
    if(c3==0 && onSeg(c,d,a)) return true;
    if(c4==0 && onSeg(c,d,b)) return true;
    return false;
}
static double dist(const Pt&a,const Pt&b){
    return hypot((double)(a.x-b.x),(double)(a.y-b.y));
}
static ll convexHullArea2(vector<Pt> p){
    sort(p.begin(),p.end(),[](const Pt&a,const Pt&b){return a.x<b.x || (a.x==b.x&&a.y<b.y);});
    p.erase(unique(p.begin(),p.end(),[](const Pt&a,const Pt&b){return a.x==b.x&&a.y==b.y;}),p.end());
    int m=p.size(); if(m<3) return 0;
    vector<Pt> h(2*m); int k=0;
    for(int i=0;i<m;i++){
        while(k>=2 && cross(h[k-2],h[k-1],p[i])<=0) k--;
        h[k++]=p[i];
    }
    for(int i=m-2,t=k+1;i>=0;i--){
        while(k>=t && cross(h[k-2],h[k-1],p[i])<=0) k--;
        h[k++]=p[i];
    }
    k--;
    ll s=0;
    for(int i=0;i<k;i++) s += h[i].x*h[(i+1)%k].y - h[i].y*h[(i+1)%k].x;
    return llabs(s);
}
struct Interval { int end; int gain2; double len; };
struct RawPocket { int startV, endV; ull edges; int gain2; double len; };
int main(){
    int n; int r; int tc=0;
    while(scanf("%d %d",&n,&r)==2){
        if(n==0 && r==0) break;
        vector<Pt> p(n);
        for(int i=0;i<n;i++) scanf("%lld %lld",&p[i].x,&p[i].y);
        tc++;
        ll base2=0;
        for(int i=0;i<n;i++) base2 += p[i].x*p[(i+1)%n].y - p[i].y*p[(i+1)%n].x;
        if(base2<0){ reverse(p.begin(),p.end()); base2=-base2; }
        ll hull2=convexHullArea2(p);
        int G=(int)max(0LL, hull2-base2);
        if(G<=0){ printf("Case %d: %.1f\n", tc, (double)base2/2.0); continue; }
        vector<ll> pref(n,0);
        for(int k=0;k<n-1;k++) pref[k+1]=pref[k] + p[k].x*p[k+1].y - p[k].y*p[k+1].x;
        auto chordOK=[&](int i,int j)->bool{
            for(int k=0;k<n;k++){
                int l=(k+1)%n;
                if(k==i||l==i||k==j||l==j){
                    int other=-1;
                    if(k==i||l==i){ other=(k==i)?l:k; if(other!=j && onSeg(p[i],p[j],p[other])) return false; }
                    if(k==j||l==j){ other=(k==j)?l:k; if(other!=i && onSeg(p[i],p[j],p[other])) return false; }
                    continue;
                }
                if(segInter(p[i],p[j],p[k],p[l])) return false;
            }
            return true;
        };
        vector<RawPocket> pockets;
        vector<int> cover(n,0);
        for(int i=0;i<n;i++){
            for(int j=i+1;j<n;j++){
                if(j==i+1 || (i==0 && j==n-1)) continue;
                if(!chordOK(i,j)) continue;
                ll s=pref[j]-pref[i] + p[j].x*p[i].y - p[j].y*p[i].x;
                int gain2=0; ull mask=0;
                if(s<0){
                    gain2=(int)(-s);
                    for(int e=i;e<j;e++) mask |= (1ULL<<e);
                } else if(base2-s<0){
                    gain2=(int)(s-base2);
                    for(int e=j;e<n;e++) mask |= (1ULL<<e);
                    for(int e=0;e<i;e++) mask |= (1ULL<<e);
                }
                if(gain2>0 && gain2<=G){
                    RawPocket rp;
                    if(s<0){ rp={i,j,mask,gain2,dist(p[i],p[j])}; }
                    else { rp={j,i,mask,gain2,dist(p[i],p[j])}; }
                    pockets.push_back(rp);
                    for(int e=0;e<n;e++) if(mask>>e&1) cover[e]++;
                }
            }
        }
        // choose cut edge with minimum pocket coverage
        int cut=0; for(int e=1;e<n;e++) if(cover[e]<cover[cut]) cut=e;
        int shift=(cut+1)%n;
        vector<Pt> q(n);
        for(int i=0;i<n;i++) q[i]=p[(shift+i)%n];
        auto rot=[&](int v){ return (v-shift+n)%n; };
        vector<vector<Interval> > starts(n);
        struct Wrap { int b,a,gain2; double len; };
        vector<Wrap> wraps;
        for(auto &rp: pockets){
            if((rp.edges>>cut)&1ULL){
                int a=rot(rp.startV), b=rot(rp.endV);
                if(a<=b) continue; // shouldn't happen
                wraps.push_back({b,a,rp.gain2,rp.len});
            } else {
                int s=rot(rp.startV), e=rot(rp.endV);
                if(s<e) starts[s].push_back({e,rp.gain2,rp.len});
            }
        }
        const double INF=1e100;
        static double dp[70][20005];
        auto runRange=[&](int L,int R, double budget)->int{
            if(budget < -1e-9) return -1;
            int W=R-L+2;
            for(int row=0; row<W; row++) for(int g=0; g<=G; g++) dp[row][g]=INF;
            dp[0][0]=0.0;
            for(int v=L; v<=R; v++){
                int row=v-L;
                double *cur=dp[row], *nxt=dp[row+1];
                for(int g=0; g<=G; g++) if(cur[g] < nxt[g]) nxt[g]=cur[g];
                for(const auto &iv: starts[v]){
                    int w=iv.end; if(w>R) continue;
                    int g2=iv.gain2; double len=iv.len;
                    double *dst=dp[w-L];
                    for(int g=0; g+g2<=G; g++){
                        double x=cur[g];
                        if(x>=INF/2) continue;
                        double nv=x+len;
                        if(nv < dst[g+g2]) dst[g+g2]=nv;
                    }
                }
            }
            int best=-1;
            double *fin=dp[W-1];
            for(int g=0; g<=G; g++) if(fin[g] <= budget + 1e-9) best=g;
            return best;
        };
        int bestG=runRange(0,n-1,(double)r);
        for(auto &w: wraps){
            double rem=(double)r-w.len;
            if(rem < -1e-9) continue;
            int sub=runRange(w.b,w.a,rem);
            if(sub>=0){
                int tot=w.gain2+sub;
                if(tot>bestG) bestG=tot;
            }
        }
        double ans=(double)(base2+bestG)/2.0;
        printf("Case %d: %.1f\n", tc, ans);
    }
    return 0;
}
