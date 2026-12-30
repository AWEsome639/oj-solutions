#include <bits/stdc++.h>
using namespace std;

struct Rect { int y0,y1,x0,x1; };

static bool overlaps(const Rect&a,const Rect&b){
    return max(a.y0,b.y0)<=min(a.y1,b.y1) && max(a.x0,b.x0)<=min(a.x1,b.x1);
}

// corner signature: 4 convex (codes 8,4,2,1) + 4 concave (14,13,11,7)
static array<int,8> cornerSig(const vector<vector<unsigned char>>& m){
    int H=m.size(), W=m[0].size();
    auto get=[&](int y,int x)->int{ return (y>=0&&y<H&&x>=0&&x<W)?m[y][x]:0; };
    array<int,8> c{}; c.fill(0);
    for(int y=-1;y<H;y++) for(int x=-1;x<W;x++){
        int v=8*get(y,x)+4*get(y,x+1)+2*get(y+1,x+1)+get(y+1,x);
        switch(v){
            case 8: c[0]++; break; case 4: c[1]++; break; case 2: c[2]++; break; case 1: c[3]++; break;
            case 14: c[4]++; break; case 13: c[5]++; break; case 11: c[6]++; break; case 7: c[7]++; break;
        }
    }
    return c;
}

static vector<Rect> maximalRects(const vector<vector<unsigned char>>& m){
    int H=m.size(), W=m[0].size();
    struct Band{ int y0,y1; vector<unsigned char> row; };
    vector<Band> bands;
    for(int y=0;y<H;){
        int y2=y;
        while(y2+1<H && m[y2+1]==m[y]) y2++;
        bands.push_back({y,y2,m[y]});
        y=y2+1;
    }
    int B=bands.size();
    vector<Rect> res;
    vector<unsigned char> cur(W);
    for(int i=0;i<B;i++){
        cur=bands[i].row;
        for(int j=i;j<B;j++){
            if(j>i){ bool any=false; for(int x=0;x<W;x++){ cur[x]&=bands[j].row[x]; any|=cur[x]; } if(!any) break; }
            int x=0;
            while(x<W){
                while(x<W && !cur[x]) x++;
                if(x>=W) break;
                int x0=x;
                while(x<W && cur[x]) x++;
                int x1=x-1;
                bool up=false,down=false;
                if(i>0){ up=true; for(int xx=x0;xx<=x1;xx++) if(!bands[i-1].row[xx]){up=false;break;} }
                if(j+1<B){ down=true; for(int xx=x0;xx<=x1;xx++) if(!bands[j+1].row[xx]){down=false;break;} }
                if(!up && !down) res.push_back({bands[i].y0,bands[j].y1,x0,x1});
            }
        }
    }
    return res;
}

static bool exclusiveOK(const vector<Rect>& rs){
    int k=rs.size();
    for(int i=0;i<k;i++){
        bool found=false;
        for(int y=rs[i].y0;y<=rs[i].y1 && !found;y++)
            for(int x=rs[i].x0;x<=rs[i].x1;x++){
                bool cov=false;
                for(int j=0;j<k;j++) if(j!=i && rs[j].y0<=y&&y<=rs[j].y1&&rs[j].x0<=x&&x<=rs[j].x1){cov=true;break;}
                if(!cov){found=true;break;}
            }
        if(!found) return false;
    }
    return true;
}

template<class F>
static bool anyPerm(const vector<Rect>& rs, F pred){
    int k=rs.size();
    vector<int> p(k); iota(p.begin(),p.end(),0);
    do{
        vector<Rect> a(k);
        for(int i=0;i<k;i++) a[i]=rs[p[i]];
        if(pred(a)) return true;
    } while(next_permutation(p.begin(),p.end()));
    return false;
}

static bool valid0(const vector<Rect>& a,int W,int H){
    if((int)a.size()!=4) return false;
    return anyPerm(a,[&](const vector<Rect>& p){
        // roles T,B,L,R
        const Rect &T=p[0],&B=p[1],&L=p[2],&R=p[3];
        if(!(T.y0==0&&T.x0==0&&T.x1==W-1)) return false;
        if(!(B.y1==H-1&&B.x0==0&&B.x1==W-1)) return false;
        if(!(L.y0==0&&L.y1==H-1&&L.x0==0)) return false;
        if(!(R.y0==0&&R.y1==H-1&&R.x1==W-1)) return false;
        if(!(B.y0-T.y1>=2 && R.x0-L.x1>=2)) return false;
        return true;
    });
}
static bool valid3(const vector<Rect>& a,int W,int H){
    if((int)a.size()!=4) return false;
    return anyPerm(a,[&](const vector<Rect>& p){
        const Rect &V=p[0],&T=p[1],&M=p[2],&B=p[3];
        if(!(V.y0==0&&V.y1==H-1&&V.x1==W-1&&V.x0>0)) return false;
        if(!(T.y0==0&&B.y1==H-1)) return false;
        if(!(T.y1<M.y0 && M.y1<B.y0)) return false;
        for(const Rect* X: {&T,&M,&B}){
            if(!(X->x1==W-1 && overlaps(*X,V) && X->x0 < V.x0)) return false;
        }
        return true;
    });
}
static bool valid7(const vector<Rect>& a,int W,int H){
    if((int)a.size()!=2) return false;
    return anyPerm(a,[&](const vector<Rect>& p){
        const Rect &T=p[0],&V=p[1];
        return T.y0==0 && T.x0==0 && T.x1==W-1 && V.y0==0 && V.y1==H-1 && V.x1==W-1
            && overlaps(T,V) && T.x0<V.x0 && T.y1<V.y1 && T.x1==V.x1;
    });
}
static bool valid4(const vector<Rect>& a,int W,int H){
    if((int)a.size()!=3) return false;
    return anyPerm(a,[&](const vector<Rect>& p){
        const Rect &R=p[0],&L=p[1],&M=p[2];
        if(!(R.y1==H-1&&R.x1==W-1&&R.x0>0)) return false;
        if(!(L.x0==0&&L.y1==M.y1)) return false;
        if(!(M.x0==0&&M.x1==W-1&&M.y0>0&&M.y1<H-1)) return false;
        if(!(L.y0<M.y0 && R.y0<M.y0 && min(L.y0,R.y0)==0)) return false;
        if(!(overlaps(L,M)&&overlaps(R,M))) return false;
        if(!(R.x0>=L.x1+2)) return false;
        return true;
    });
}
static bool valid2(const vector<Rect>& a,int W,int H){
    if((int)a.size()!=5) return false;
    return anyPerm(a,[&](const vector<Rect>& p){
        const Rect &T=p[0],&R=p[1],&M=p[2],&L=p[3],&B=p[4];
        if(!(T.y0==0 && T.x1==R.x1 && T.x0<R.x0)) return false;
        if(!(R.y0==0 && R.y1==M.y1)) return false;
        if(!(M.x0==L.x0 && M.x1==R.x1 && T.y1<M.y0 && M.y1<B.y0)) return false;
        if(!(L.y1==H-1 && L.y0==M.y0 && L.x0==M.x0)) return false;
        if(!(B.y1==H-1 && B.x0==L.x0 && B.x1>L.x1)) return false;
        if(!(R.x0>=L.x1+2)) return false;
        return true;
    });
}
static bool valid6(const vector<Rect>& a,int W,int H){
    if((int)a.size()!=5) return false;
    return anyPerm(a,[&](const vector<Rect>& p){
        const Rect &L=p[0],&T=p[1],&M=p[2],&C=p[3],&B=p[4];
        if(!(L.y0==0&&L.y1==H-1&&L.x0==0)) return false;
        if(!(T.y0==0&&T.x0==0&&T.y1<M.y0&&T.x1>L.x1)) return false;
        if(!(M.x0==0&&M.x1==C.x1&&M.y0>0&&M.y1<B.y0)) return false;
        if(!(B.y1==H-1&&B.x0==0&&B.x1==C.x1)) return false;
        if(!(C.y0==M.y0&&C.y1==H-1&&C.x0>=L.x1+2)) return false;
        if(!(T.x1==W-1||C.x1==W-1)) return false;
        if(!(overlaps(T,L)&&overlaps(M,L)&&overlaps(M,C)&&overlaps(B,L)&&overlaps(B,C))) return false;
        return true;
    });
}
static bool valid8(const vector<Rect>& a,int W,int H){
    if((int)a.size()!=5) return false;
    return anyPerm(a,[&](const vector<Rect>& p){
        const Rect &L=p[0],&R=p[1],&T=p[2],&M=p[3],&B=p[4];
        if(!(L.y0==0&&L.y1==H-1&&L.x0==0)) return false;
        if(!(R.y0==0&&R.y1==H-1&&R.x1==W-1)) return false;
        if(!(R.x0>=L.x1+2)) return false;
        if(!(T.y0==0&&T.x0==0&&T.x1==W-1&&T.y1<M.y0)) return false;
        if(!(M.x0==0&&M.x1==W-1&&M.y1<B.y0)) return false;
        if(!(B.y1==H-1&&B.x0==0&&B.x1==W-1)) return false;
        if(!(overlaps(T,L)&&overlaps(T,R)&&overlaps(M,L)&&overlaps(M,R)&&overlaps(B,L)&&overlaps(B,R))) return false;
        return true;
    });
}

static Rect mirrorX(const Rect&r,int W){ return {r.y0,r.y1,W-1-r.x1,W-1-r.x0}; }
static Rect rot180(const Rect&r,int W,int H){ return {H-1-r.y1,H-1-r.y0,W-1-r.x1,W-1-r.x0}; }

static int classifyComp(const vector<vector<unsigned char>>& m){
    int H=m.size(), W=m[0].size();
    auto sig=cornerSig(m);
    static const map<array<int,8>, vector<int>> SIGS={
        {{1,1,1,1,1,1,1,1},{0}},
        {{1,1,1,1,0,0,0,0},{1}},
        {{2,2,2,2,1,1,1,1},{2,5}},
        {{1,3,3,1,2,0,0,2},{3}},
        {{1,2,2,2,1,0,1,1},{4}},
        {{2,1,1,2,1,2,2,1},{6}},
        {{1,2,1,1,1,0,0,0},{7}},
        {{1,1,1,1,2,2,2,2},{8}},
        {{1,2,2,1,2,1,1,2},{9}},
    };
    auto it=SIGS.find(sig);
    if(it==SIGS.end()) return -1;
    vector<Rect> rs=maximalRects(m);
    auto excl=[&](){ return exclusiveOK(rs); };
    for(int d: it->second){
        int need = (d==1?1: d==7?2: d==4?3: (d==0||d==3)?4:5);
        if((int)rs.size()!=need) continue;
        if(!excl()) continue;
        bool ok=false;
        if(d==0) ok=valid0(rs,W,H);
        else if(d==1) ok=((int)rs.size()==1 && rs[0].y0==0&&rs[0].y1==H-1&&rs[0].x0==0&&rs[0].x1==W-1);
        else if(d==3) ok=valid3(rs,W,H);
        else if(d==4) ok=valid4(rs,W,H);
        else if(d==6) ok=valid6(rs,W,H);
        else if(d==7) ok=valid7(rs,W,H);
        else if(d==8) ok=valid8(rs,W,H);
        else if(d==2) ok=valid2(rs,W,H);
        else if(d==5){ vector<Rect> mr; for(auto&r:rs) mr.push_back(mirrorX(r,W)); ok=valid2(mr,W,H); }
        else if(d==9){ vector<Rect> rr; for(auto&r:rs) rr.push_back(rot180(r,W,H)); ok=valid6(rr,W,H); }
        if(ok) return d;
    }
    return -1;
}

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int R,C, tc=0;
    while(cin>>R>>C){
        if(R==0&&C==0) break;
        vector<string> g(R);
        for(int i=0;i<R;i++) cin>>g[i];
        vector<vector<unsigned char>> vis(R, vector<unsigned char>(C,0));
        long long ans=0;
        int dy[4]={1,-1,0,0}, dx[4]={0,0,1,-1};
        vector<pair<int,int>> q; q.reserve(R*C);
        for(int sr=0;sr<R;sr++) for(int sc=0;sc<C;sc++){
            if(g[sr][sc]!='1' || vis[sr][sc]) continue;
            q.clear(); q.push_back({sr,sc}); vis[sr][sc]=1;
            int miny=sr,maxy=sr,minx=sc,maxx=sc;
            for(size_t qi=0; qi<q.size(); qi++){
                int y=q[qi].first, x=q[qi].second;
                miny=min(miny,y); maxy=max(maxy,y); minx=min(minx,x); maxx=max(maxx,x);
                for(int dir=0;dir<4;dir++){
                    int ny=y+dy[dir], nx=x+dx[dir];
                    if(ny>=0&&ny<R&&nx>=0&&nx<C && g[ny][nx]=='1' && !vis[ny][nx]){
                        vis[ny][nx]=1; q.push_back({ny,nx});
                    }
                }
            }
            int h=maxy-miny+1, w=maxx-minx+1;
            vector<vector<unsigned char>> m(h, vector<unsigned char>(w,0));
            for(auto& pt:q) m[pt.first-miny][pt.second-minx]=1;
            int d=classifyComp(m);
            if(d>0) ans+=d;
        }
        cout<<"Case #"<<(++tc)<<": "<<ans<<"\n";
    }
    return 0;
}
