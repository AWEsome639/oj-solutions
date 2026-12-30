#include <bits/stdc++.h>
using namespace std;
static int N;
struct Perm { array<int,52> a; };
static Perm permId(){ Perm p; for(int i=0;i<N;i++)p.a[i]=i; return p; }
static bool permEq(const Perm&x,const Perm&y){ for(int i=0;i<N;i++) if(x.a[i]!=y.a[i])return false; return true; }
static Perm permMul(const Perm&p,const Perm&q){ // apply p then q
    Perm r; for(int i=0;i<N;i++) r.a[i]=q.a[p.a[i]]; return r;
}
static Perm permInv(const Perm&p){ Perm r; for(int i=0;i<N;i++) r.a[p.a[i]]=i; return r; }
static Perm permPow(Perm p,long long e){
    if(e<0){p=permInv(p);e=-e;}
    Perm r=permId(); while(e){ if(e&1)r=permMul(r,p); p=permMul(p,p); e>>=1;} return r;
}
static long long permOrder(const Perm&p){
    vector<int> vis(N,0); long long o=1;
    for(int i=0;i<N;i++) if(!vis[i]){ int l=0,j=i; while(!vis[j]){vis[j]=1;j=p.a[j];l++;} o=o/std::gcd(o,(long long)l)*l; }
    return o;
}
static int permParity(const Perm&p){
    vector<int> vis(N,0); int par=0;
    for(int i=0;i<N;i++) if(!vis[i]){ int l=0,j=i; while(!vis[j]){vis[j]=1;j=p.a[j];l++;} par^=(l-1)&1; }
    return par;
}
static void getCycles(const Perm&p, vector<vector<int>>& cycles){ cycles.clear(); vector<int> vis(N,0); for(int i=0;i<N;i++) if(!vis[i]){ vector<int> c; int j=i; while(!vis[j]){vis[j]=1;c.push_back(j);j=p.a[j];} cycles.push_back(c);} }
static bool sameCycleType(const Perm&p,const Perm&q){
    vector<vector<int>> a,b; getCycles(p,a); getCycles(q,b);
    vector<int> x,y; for(auto&c:a)x.push_back(c.size()); for(auto&c:b)y.push_back(c.size()); sort(x.begin(),x.end()); sort(y.begin(),y.end()); return x==y;
}
static Perm permTrans(int x,int y){ Perm p=permId(); swap(p.a[x],p.a[y]); return p; }
static Perm permCyc3(int x,int y,int z){ Perm p=permId(); p.a[x]=y;p.a[y]=z;p.a[z]=x; return p; }
static bool getCyclePts(const Perm&p,int&x,int&y,int&z){
    x=-1; for(int i=0;i<N;i++) if(p.a[i]!=i){ x=i; y=p.a[x]; z=p.a[y]; if(z<0||p.a[z]!=x||z==x||y==x||y==z) return false; return true; }
    return false;
}

static long long ORD[2];
using Word = vector<pair<int,long long>>;
static void appendRun(Word& w,int gen,long long e){
    long long mod=ORD[gen]; e%=mod; if(e<0)e+=mod; if(e==0) return;
    if(!w.empty() && w.back().first==gen){
        long long ne=(w.back().second+e)%mod; w.pop_back();
        if(ne) w.push_back({gen,ne});
    } else w.push_back({gen,e});
}
static void appendWord(Word& dst,const Word& src){ for(auto &pr:src) appendRun(dst,pr.first,pr.second); }
static Word invertWord(const Word& src){ Word r; for(int i=(int)src.size()-1;i>=0;i--) appendRun(r,src[i].first,-src[i].second); return r; }
static Perm evalWord(const Word& w,const Perm& A,const Perm& B){
    Perm cur=permId();
    for(auto &pr:w){ Perm g = pr.first==0?A:B; cur=permMul(cur,permPow(g,pr.second)); }
    return cur;
}

// BFS arrays pair/triple
static int parP[2704]; static signed char mvP[2704]; static int qP[2704];
static int parT[140608]; static signed char mvT[140608]; static int qT[140608];

// returns max depth, or -1 if not complete
static int pairBFS(const Perm&A,const Perm&B){
    int u=-1,v=-1; for(int i=0;i<N;i++) if(A.a[i]!=i){u=i;v=A.a[u];break;}
    if(u<0||v<0||A.a[v]!=u) return -1;
    Perm gens[4]={A,B,permInv(A),permInv(B)};
    int states=N*N; for(int i=0;i<states;i++) parP[i]=-1;
    int start=u*N+v; parP[start]=-2; int head=0,tail=0; qP[tail++]=start; int count=1; int depth=0;
    while(head<tail){
        int levelEnd=tail;
        while(head<levelEnd){
            int idx=qP[head++]; int x=idx/N,y=idx%N;
            for(int mi=0;mi<4;mi++){
                int nx=gens[mi].a[x], ny=gens[mi].a[y];
                int nidx=nx*N+ny;
                if(parP[nidx]==-1){ parP[nidx]=idx; mvP[nidx]=mi; qP[tail++]=nidx; count++; }
            }
        }
        depth++;
    }
    if(count!=N*(N-1)) return -1;
    return depth-1;
}
static int tripleBFS(const Perm&A,const Perm&B,const Perm&tau){
    int c0=-1,c1=-1,c2=-1; if(!getCyclePts(tau,c0,c1,c2)) return -1;
    Perm gens[4]={A,B,permInv(A),permInv(B)};
    int states=N*N*N; for(int i=0;i<states;i++) parT[i]=-1;
    int start=(c0*N+c1)*N+c2; parT[start]=-2; int head=0,tail=0; qT[tail++]=start; int count=1; int depth=0;
    while(head<tail){
        int levelEnd=tail;
        while(head<levelEnd){
            int idx=qT[head++]; int z=idx%N; int t=idx/N; int y=t%N; int x=t/N;
            for(int mi=0;mi<4;mi++){
                int nx=gens[mi].a[x], ny=gens[mi].a[y], nz=gens[mi].a[z];
                int nidx=(nx*N+ny)*N+nz;
                if(parT[nidx]==-1){ parT[nidx]=idx; mvT[nidx]=mi; qT[tail++]=nidx; count++; }
            }
        }
        depth++;
    }
    if(count!=N*(N-1)*(N-2)) return -1;
    return depth-1;
}

static void reconstructPath(int state,int par[],signed char mv[],int mulN,Word& path){
    vector<int> moves; int cur=state;
    while(par[cur]!=-2){ moves.push_back((int)mv[cur]); cur=par[cur]; }
    reverse(moves.begin(),moves.end());
    for(int mi: moves){ int gen=mi%2; int sign=(mi<2?1:-1); appendRun(path,gen,sign); }
}

static bool pairWordForTrans(const Perm& T, const Word& tauWord, const Perm& A, const Perm& B, Word& out){
    int x=-1,y=-1; for(int i=0;i<N;i++) if(T.a[i]!=i){ x=i; y=T.a[x]; break; }
    if(x<0) { out.clear(); return true; }
    if(T.a[y]!=x) return false;
    int idx=x*N+y; if(parP[idx]==-1) return false;
    Word path; reconstructPath(idx,parP,mvP,N,path);
    Word invPath=invertWord(path);
    out.clear(); appendWord(out,invPath); appendWord(out,tauWord); appendWord(out,path);
    return permEq(evalWord(out,A,B),T);
}
static bool tripleWordFor3(const Perm& T, const Word& tauWord, const Perm& A, const Perm& B, Word& out){
    int x=-1,y=-1,z=-1; if(!getCyclePts(T,x,y,z)) return false;
    int idx=(x*N+y)*N+z; if(parT[idx]==-1) return false;
    Word path; reconstructPath(idx,parT,mvT,N,path);
    Word invPath=invertWord(path);
    out.clear(); appendWord(out,invPath); appendWord(out,tauWord); appendWord(out,path);
    return permEq(evalWord(out,A,B),T);
}

static vector<Perm> decomposeTranspositions(const Perm& target){
    Perm cur=permId(); vector<Perm> seq;
    for(int i=0;i<N;i++){
        while(cur.a[i]!=target.a[i]){
            int v=cur.a[i], w=target.a[i];
            int j=-1; for(int t=0;t<N;t++) if(cur.a[t]==w){j=t;break;}
            if(j<0) break;
            Perm Y=permTrans(v,w);
            cur=permMul(cur,Y); seq.push_back(Y);
        }
    }
    return seq;
}
static vector<Perm> decomposeEven(const Perm& target){
    vector<Perm> seq=decomposeTranspositions(target);
    vector<Perm> res;
    if(seq.size()%2) return res; // shouldn't
    for(size_t idx=0;idx<seq.size();idx+=2){
        Perm P=permMul(seq[idx],seq[idx+1]);
        if(permEq(P,permId())) continue;
        vector<int> supp; for(int i=0;i<N;i++) if(P.a[i]!=i) supp.push_back(i);
        if(supp.size()==3){ res.push_back(P); }
        else if(supp.size()==4){
            vector<Perm> gens;
            for(int omit=0;omit<4;omit++){
                vector<int> tri; for(int t=0;t<4;t++) if(t!=omit) tri.push_back(supp[t]);
                gens.push_back(permCyc3(tri[0],tri[1],tri[2]));
                gens.push_back(permCyc3(tri[0],tri[2],tri[1]));
            }
            bool found=false;
            for(auto &g1:gens){ if(found)break; for(auto &g2:gens){ if(permEq(permMul(g1,g2),P)){ res.push_back(g1); res.push_back(g2); found=true; break; } } }
            if(!found) return {};
        } else {
            return {};
        }
    }
    // verify
    Perm cur=permId(); for(auto &g:res) cur=permMul(cur,g);
    if(!permEq(cur,target)) return {};
    return res;
}

// ---------- random generators ----------
static mt19937 rng(987654321);
static Perm randomPerm(){ vector<int> v(N); iota(v.begin(),v.end(),0); shuffle(v.begin(),v.end(),rng); Perm p; for(int i=0;i<N;i++)p.a[i]=v[i]; return p; }
static int randint(int a,int b){ uniform_int_distribution<int> d(a,b); return d(rng); }

static bool genTargetedCandidate(const Perm&A,int wantOdd,Perm&B,long long&m,Perm&tau){
    vector<vector<int>> cycs; getCycles(A,cycs);
    vector<int> fixed; vector<vector<int>> nontriv;
    for(auto &c:cycs){ if(c.size()==1) fixed.push_back(c[0]); else nontriv.push_back(c); }
    if(nontriv.empty()) return false;
    int F=fixed.size(), NN=N-F;
    for(int outer=0; outer<40; outer++){
        auto C=nontriv[randint(0,(int)nontriv.size()-1)];
        if(C.size()<2) continue;
        int i1=randint(0,(int)C.size()-1), i2=randint(0,(int)C.size()-2); if(i2>=i1) i2++;
        int x=C[i1], y=C[i2];
        vector<int> Ls; for(int L=N-3;L>=2;L--) if(L%3!=0) Ls.push_back(L);
        shuffle(Ls.begin(),Ls.end(),rng);
        int maxLTest=min((int)Ls.size(),10);
        for(int li=0; li<maxLTest; li++){
            int L=Ls[li]; int r=N-3-L; if(r<0) continue;
            vector<int> qs={0,1,2}; shuffle(qs.begin(),qs.end(),rng);
            for(int q:qs){
                if(q>F) continue;
                if(2-q>NN-2) continue;
                if(F-q+1>L) continue;
                if(NN-4+q-r<0) continue;
                vector<int> fixedOther; for(int p:fixed) if(p!=x) fixedOther.push_back(p);
                vector<int> nonfixedOther; for(int p=0;p<N;p++) if(A.a[p]!=p && p!=x && p!=y) nonfixedOther.push_back(p);
                if((int)fixedOther.size()<q || (int)nonfixedOther.size()<2-q) continue;
                shuffle(fixedOther.begin(),fixedOther.end(),rng); shuffle(nonfixedOther.begin(),nonfixedOther.end(),rng);
                vector<int> c3; c3.push_back(x); for(int t=0;t<q;t++) c3.push_back(fixedOther[t]); for(int t=0;t<2-q;t++) c3.push_back(nonfixedOther[t]);
                set<int> c3set(c3.begin(),c3.end());
                if(c3set.count(y)) continue;
                vector<int> fixedLeft; for(int p:fixed) if(!c3set.count(p)) fixedLeft.push_back(p);
                vector<int> required; required.push_back(y); for(int p:fixedLeft) required.push_back(p);
                vector<int> poolNon; for(int p=0;p<N;p++) if(A.a[p]!=p && !c3set.count(p) && p!=y) poolNon.push_back(p);
                int need=L-(int)required.size();
                if(need<0 || (int)poolNon.size()<need) continue;
                shuffle(poolNon.begin(),poolNon.end(),rng);
                vector<int> big=required; for(int t=0;t<need;t++) big.push_back(poolNon[t]);
                vector<int> resid(poolNon.begin()+need,poolNon.end());
                if((int)resid.size()!=r) continue;
                for(int tr=0; tr<25; tr++){
                    int npairs=randint(0,r/2);
                    int par=((L-1)+npairs)&1;
                    if(wantOdd!=-1 && par!=wantOdd) continue;
                    vector<int> c3p=c3; shuffle(c3p.begin(),c3p.end(),rng);
                    vector<int> bigp=big; shuffle(bigp.begin(),bigp.end(),rng);
                    vector<int> rp=resid; shuffle(rp.begin(),rp.end(),rng);
                    Perm cand=permId();
                    cand.a[c3p[0]]=c3p[1]; cand.a[c3p[1]]=c3p[2]; cand.a[c3p[2]]=c3p[0];
                    for(int t=0;t<L;t++) cand.a[bigp[t]]=bigp[(t+1)%L];
                    for(int t=0;t<npairs;t++){ int u=rp[2*t], v=rp[2*t+1]; swap(cand.a[u],cand.a[v]); }
                    if(wantOdd!=-1 && permParity(cand)!=wantOdd) continue;
                    long long mm=2LL*L;
                    Perm tperm=permPow(cand,mm);
                    int a1,b1,c1; if(!getCyclePts(tperm,a1,b1,c1)) continue;
                    B=cand; m=mm; tau=tperm; return true;
                }
            }
        }
    }
    return false;
}
static bool genPartitionCandidate(const Perm&A,int wantOdd,Perm&B,long long&m,Perm&tau){
    vector<vector<int>> cycs; getCycles(A,cycs);
    vector<int> fixed, nonfixed;
    vector<int> cycOf(N);
    for(int ci=0;ci<(int)cycs.size();ci++){
        for(int x:cycs[ci]) cycOf[x]=ci;
        if(cycs[ci].size()==1) fixed.push_back(cycs[ci][0]); else nonfixed.push_back(cycs[ci][0]);
    }
    // Wait nonfixed should be ALL nonfixed points, not just reps
    nonfixed.clear();
    for(int x=0;x<N;x++) if(A.a[x]!=x) nonfixed.push_back(x);
    int R=N-3;
    if(R<1) return false;
    for(int attempt=0; attempt<400; attempt++){
        int cchoices[4]={1,2,2,3};
        int c=cchoices[randint(0,3)];
        if(c+1 > (int)nonfixed.size()) continue;
        if(R < c) continue;
        vector<int> lens;
        bool oklen=false;
        for(int tt=0; tt<40; tt++){
            if(c==1){
                if(R%3==0) continue;
                lens={R}; oklen=true; break;
            } else {
                if(R-1 < c-1) continue;
                set<int> cuts;
                while((int)cuts.size()<c-1) cuts.insert(randint(1,R-1));
                vector<int> cv(cuts.begin(),cuts.end());
                vector<int> pts; pts.push_back(0); for(int x:cv) pts.push_back(x); pts.push_back(R);
                lens.clear(); bool good=true;
                for(int i=0;i<c;i++){ int L=pts[i+1]-pts[i]; if(L<=0||L%3==0) good=false; lens.push_back(L); }
                if(good){ oklen=true; break; }
            }
        }
        if(!oklen) continue;
        int groups=c+1;
        vector<int> caps(groups); caps[0]=3; for(int i=0;i<c;i++) caps[i+1]=lens[i];
        vector<int> nf=nonfixed; shuffle(nf.begin(),nf.end(),rng);
        vector<vector<int>> assign(groups);
        for(int gi=0; gi<groups; gi++) assign[gi].push_back(nf[gi]);
        vector<int> rest;
        for(int i=groups;i<(int)nf.size();i++) rest.push_back(nf[i]);
        vector<int> fx=fixed; shuffle(fx.begin(),fx.end(),rng);
        for(int x:fx) rest.push_back(x);
        shuffle(rest.begin(),rest.end(),rng);
        int idx=0; bool ok=true; int totalRest=rest.size();
        for(int gi=0; gi<groups; gi++){
            int need=caps[gi]-1;
            if(need<0 || idx+need>totalRest){ ok=false; break; }
            for(int t=0;t<need;t++) assign[gi].push_back(rest[idx++]);
        }
        if(!ok || idx!=totalRest) continue;
        // connectivity via A cycles
        vector<int> par(groups); iota(par.begin(),par.end(),0);
        function<int(int)> findf=[&](int x){ while(par[x]!=x){par[x]=par[par[x]];x=par[x];} return x; };
        auto unite=[&](int a,int b){ a=findf(a); b=findf(b); if(a!=b) par[a]=b; };
        vector<int> gid(N,-1);
        for(int gi=0; gi<groups; gi++) for(int x:assign[gi]) gid[x]=gi;
        for(auto &cy:cycs){
            int first=-1;
            for(int x:cy){ if(first<0) first=gid[x]; else if(gid[x]!=first) unite(first,gid[x]); }
        }
        int root=findf(0); bool conn=true;
        for(int gi=1;gi<groups;gi++) if(findf(gi)!=root){conn=false;break;}
        if(!conn) continue;
        int parB=0; for(int L:lens) parB^=((L-1)&1);
        if(wantOdd!=-1 && parB!=wantOdd) continue;
        // build B
        Perm cand=permId();
        vector<int> t3=assign[0]; shuffle(t3.begin(),t3.end(),rng);
        cand.a[t3[0]]=t3[1]; cand.a[t3[1]]=t3[2]; cand.a[t3[2]]=t3[0];
        for(int gi=1; gi<groups; gi++){
            vector<int> tp=assign[gi]; shuffle(tp.begin(),tp.end(),rng);
            int L=tp.size();
            for(int i2=0;i2<L;i2++) cand.a[tp[i2]]=tp[(i2+1)%L];
        }
        if(wantOdd!=-1 && permParity(cand)!=wantOdd) continue;
        long long mm=1;
        for(int L:lens) mm=mm/std::gcd(mm,(long long)L)*L;
        if(mm%3==0) continue;
        Perm tperm=permPow(cand,mm);
        int a1,b1,c1; if(!getCyclePts(tperm,a1,b1,c1)) continue;
        B=cand; m=mm; tau=tperm; return true;
    }
    return false;
}
static bool genGenericCandidate(const Perm&A,int wantOdd,Perm&B,long long&m,Perm&tau){
    static const int ms[]={2,4,5,7,8,10,11,13,14,16,17,19,20,22,23,25,26,28,29,31,32,35,37,40,41,43,44,46,47,49,50,52};
    int M=sizeof(ms)/sizeof(ms[0]);
    for(int outer=0; outer<200; outer++){
        int mm=ms[randint(0,M-1)];
        vector<int> divs; for(int d=1;d<=mm;d++) if(mm%d==0) divs.push_back(d);
        int rem=N-3; vector<int> lens; bool ok=true;
        while(rem>0){
            vector<int> choices; for(int d:divs) if(d<=rem) choices.push_back(d);
            if(choices.empty()){ok=false;break;}
            int d=choices[randint(0,(int)choices.size()-1)]; lens.push_back(d); rem-=d;
        }
        if(!ok) continue;
        vector<int> pts(N); iota(pts.begin(),pts.end(),0); shuffle(pts.begin(),pts.end(),rng);
        Perm cand=permId();
        cand.a[pts[0]]=pts[1]; cand.a[pts[1]]=pts[2]; cand.a[pts[2]]=pts[0];
        int idx=3;
        for(int L:lens){ int st=idx; for(int t=0;t<L;t++) cand.a[pts[st+t]]=pts[st+(t+1)%L]; idx+=L; }
        if(wantOdd!=-1 && permParity(cand)!=wantOdd) continue;
        Perm tperm=permPow(cand,mm);
        int a1,b1,c1; if(!getCyclePts(tperm,a1,b1,c1)) continue;
        B=cand; m=mm; tau=tperm; return true;
    }
    return false;
}

// ---------- cyclic solver (a = identity) ----------
static long long modInverse(long long a,long long mod){
    long long b=mod,u=1,v=0;
    while(b){ long long t=a/b; a-=t*b; swap(a,b); u-=t*v; swap(u,v); }
    u%=mod; if(u<0)u+=mod; return u;
}
static long long powerExponent(const Perm& b,const Perm& c){
    vector<int> cid(N,-1),pos(N,-1),len(N,-1);
    vector<vector<int>> cycles; getCycles(b,cycles);
    for(int ci=0;ci<(int)cycles.size();ci++){ int l=cycles[ci].size(); for(int t=0;t<l;t++){ int v=cycles[ci][t]; cid[v]=ci; pos[v]=t; len[v]=l; } }
    long long r=0, mod=1;
    for(auto &cy: cycles){
        int l=cy.size(); int s0=cy[0]; int y=c.a[s0];
        if(cid[y]!=cid[s0]) return -1;
        int shift=(pos[y]-pos[s0]+l)%l;
        for(int x:cy){
            int yy=c.a[x];
            if(cid[yy]!=cid[x]) return -1;
            int sh=(pos[yy]-pos[x]+l)%l;
            if(sh!=shift) return -1;
        }
        if(l==1) continue;
        // combine r ≡ shift (mod l)
        long long g=std::gcd(mod,(long long)l);
        long long diff=(long long)shift-r;
        if(diff%g!=0) return -1;
        long long l1=l/g;
        if(l1>1){
            long long m1=mod/g;
            long long inv=modInverse(m1%l1,l1);
            long long rhs=(diff/g)%l1; if(rhs<0)rhs+=l1;
            long long t=(long long)((__int128)rhs*inv%l1);
            long long newmod=mod*l1;
            r=(r+mod*t)%newmod; if(r<0)r+=newmod; mod=newmod;
        }
    }
    return r;
}
static bool buildCyclicB(const vector<int>& idxs,const vector<Perm>& targets,Perm& outB){
    vector<Perm> els; for(int i:idxs) if(!permEq(targets[i],permId())) els.push_back(targets[i]);
    if(els.empty()){ outB=permId(); return true; }
    for(size_t i=0;i<els.size();i++)for(size_t j=i+1;j<els.size();j++) if(!permEq(permMul(els[i],els[j]),permMul(els[j],els[i]))) return false;
    vector<long long> ords; long long L=1;
    for(auto &e:els){ long long o=permOrder(e); ords.push_back(o); L=std::lcm(L,o); }
    Perm b=permId();
    long long tmp=L;
    for(long long p=2;p*p<=tmp;p++) if(tmp%p==0){
        int e=0; long long pe=1; while(tmp%p==0){tmp/=p;e++;pe*=p;}
        int best=-1;
        for(size_t j=0;j<els.size();j++){ long long o=ords[j]; int v=0; while(o%p==0){o/=p;v++;} if(v==e){best=j;break;} }
        if(best<0) return false;
        Perm xp=permPow(els[best], ords[best]/pe);
        b=permMul(b,xp);
    }
    if(tmp>1){
        long long p=tmp; int e=1; long long pe=p;
        int best=-1; for(size_t j=0;j<els.size();j++){ long long o=ords[j]; if(o%p==0){best=j;break;} }
        if(best<0) return false;
        Perm xp=permPow(els[best], ords[best]/pe);
        b=permMul(b,xp);
    }
    for(int i:idxs) if(powerExponent(b,targets[i])<0) return false;
    outB=b; return true;
}
static void solveCyclic(const Perm&A,const vector<Perm>& targets,Perm& bestB,vector<pair<bool,Word>>& lines){
    int k=targets.size();
    int bestCnt=-1,bestMask=0; bestB=permId();
    for(int mask=1; mask<(1<<k); mask++){
        vector<int> idxs; int pc=0;
        for(int i=0;i<k;i++) if(mask>>i&1){ idxs.push_back(i); pc++; }
        if(pc<bestCnt) continue;
        Perm b;
        if(buildCyclicB(idxs,targets,b)){
            if(pc>bestCnt){ bestCnt=pc; bestMask=mask; bestB=b; }
        }
    }
    ORD[1]=permOrder(bestB);
    lines.clear();
    for(int i=0;i<k;i++){
        long long e=powerExponent(bestB,targets[i]);
        if(e<0){ lines.push_back({false,{}}); }
        else if(e==0){ lines.push_back({true,{}}); }
        else { Word w; appendRun(w,1,e); lines.push_back({true,w}); }
    }
    // note: if a=id and word is b^e, normalization/printing will prepend A^0 -> "2 0 e"
}

// ---------- small brute force n<=4 ----------
static void solveSmall(const Perm&A,const vector<Perm>& targets,Perm& bestB,vector<pair<bool,Word>>& lines){
    int k=targets.size();
    vector<int> bv(N); iota(bv.begin(),bv.end(),0);
    int bestCnt=-1;
    auto buildGroup=[&](const Perm&B, vector<Perm>& elems, vector<int>* parent, vector<signed char>* moveg){
        elems.clear(); elems.push_back(permId());
        if(parent){parent->clear(); parent->push_back(-1); moveg->clear(); moveg->push_back(-1);}
        for(size_t idx=0; idx<elems.size(); idx++){
            Perm cur=elems[idx];
            for(int gi=0; gi<2; gi++){
                Perm g = gi==0?A:B;
                Perm nxt=permMul(cur,g);
                int found=-1; for(int j=0;j<(int)elems.size();j++) if(permEq(elems[j],nxt)){found=j;break;}
                if(found<0){ elems.push_back(nxt); if(parent){parent->push_back(idx); moveg->push_back(gi);} }
            }
        }
    };
    do {
        Perm B; for(int i=0;i<N;i++) B.a[i]=bv[i];
        vector<Perm> elems; buildGroup(B,elems,nullptr,nullptr);
        int cnt=0; for(auto &c:targets){ for(auto &e:elems) if(permEq(c,e)){cnt++;break;} }
        if(cnt>bestCnt){ bestCnt=cnt; bestB=B; }
    } while(next_permutation(bv.begin(),bv.end()));
    ORD[1]=permOrder(bestB);
    // rebuild for bestB with parent
    vector<Perm> elems; vector<int> parent; vector<signed char> moveg;
    buildGroup(bestB,elems,&parent,&moveg);
    lines.clear();
    for(auto &c:targets){
        int idx=-1; for(int j=0;j<(int)elems.size();j++) if(permEq(c,elems[j])){idx=j;break;}
        if(idx<0){ lines.push_back({false,{}}); continue; }
        vector<int> moves; int cur=idx;
        while(parent[cur]!=-1){ moves.push_back((int)moveg[cur]); cur=parent[cur]; }
        reverse(moves.begin(),moves.end());
        Word w; for(int gi:moves) appendRun(w,gi,1);
        lines.push_back({true,w});
    }
}

// ---------- expression builders ----------
static bool expressAllTriple(const Perm&A,const Perm&B,const Word& tauWord,bool hasOdd,const Perm& Operm,const Word& Oword,const vector<Perm>& targets,vector<pair<bool,Word>>& lines){
    lines.clear();
    for(auto &c:targets){
        if(permEq(c,permId())){ lines.push_back({true,{}}); continue; }
        Perm even=c; Word suffix;
        if(permParity(c)==1){
            if(!hasOdd) return false;
            even=permMul(c,permInv(Operm));
            suffix=Oword;
        }
        vector<Perm> cycs=decomposeEven(even);
        if(cycs.empty() && !permEq(even,permId())) return false;
        Word w;
        for(auto &cy:cycs){
            Word wc; if(!tripleWordFor3(cy,tauWord,A,B,wc)) return false;
            appendWord(w,wc);
        }
        appendWord(w,suffix);
        if((int)w.size() + (!w.empty() && w[0].first==1?1:0) > 500000) return false;
        if(!permEq(evalWord(w,A,B),c)) return false;
        lines.push_back({true,w});
    }
    return true;
}
static bool expressAllPair(const Perm&A,const Perm&B,const Word& tauWord,const vector<Perm>& targets,vector<pair<bool,Word>>& lines){
    lines.clear();
    for(auto &c:targets){
        if(permEq(c,permId())){ lines.push_back({true,{}}); continue; }
        vector<Perm> seq=decomposeTranspositions(c);
        Word w;
        for(auto &Y:seq){
            Word wc; if(!pairWordForTrans(Y,tauWord,A,B,wc)) return false;
            appendWord(w,wc);
        }
        if((int)w.size() + (!w.empty() && w[0].first==1?1:0) > 500000) return false;
        if(!permEq(evalWord(w,A,B),c)) return false;
        lines.push_back({true,w});
    }
    return true;
}

static Perm gA,gB; static vector<pair<bool,Word>> gLines;

static bool solveTrans(const Perm&A,const vector<Perm>& targets){
    Word tauWord; appendRun(tauWord,0,1);
    for(int tries=0;tries<300;tries++){
        Perm B=randomPerm();
        int dep=pairBFS(A,B);
        if(dep<0) continue;
        ORD[1]=permOrder(B);
        vector<pair<bool,Word>> lines;
        if(expressAllPair(A,B,tauWord,targets,lines)){ gB=B; gLines=lines; return true; }
    }
    return false;
}
static bool solvePure3(const Perm&A,const vector<Perm>& targets){
    bool needOdd=false; for(auto &c:targets) if(permParity(c)==1) needOdd=true;
    Word tauWord; appendRun(tauWord,0,1);
    for(int tries=0;tries<400;tries++){
        Perm B=randomPerm();
        if(needOdd && permParity(B)==0) continue;
        int dep=tripleBFS(A,B,A);
        if(dep<0) continue;
        ORD[1]=permOrder(B);
        bool hasOdd=false; Perm Operm=permId(); Word Oword;
        if(permParity(A)==1){ hasOdd=true; Operm=A; appendRun(Oword,0,1); }
        else if(permParity(B)==1){ hasOdd=true; Operm=B; appendRun(Oword,1,1); }
        vector<pair<bool,Word>> lines;
        if(expressAllTriple(A,B,tauWord,hasOdd,Operm,Oword,targets,lines)){ gB=B; gLines=lines; return true; }
    }
    return false;
}
static bool solveGeneral(const Perm&A,const vector<Perm>& targets){
    bool needOdd=false; for(auto &c:targets) if(permParity(c)==1) needOdd=true;
    int wantOdd = (permParity(A)==0 && needOdd) ? 1 : -1;
    for(int tries=0;tries<600;tries++){
        Perm B; long long m; Perm tau;
        bool okcand;
        if(tries<300) okcand=genPartitionCandidate(A,wantOdd,B,m,tau);
        else if(tries<500) okcand=genTargetedCandidate(A,wantOdd,B,m,tau);
        else okcand=genGenericCandidate(A,wantOdd,B,m,tau);
        if(!okcand) continue;
        int dep=tripleBFS(A,B,tau);
        if(dep<0) continue;
        if(dep>2000) continue;
        ORD[1]=permOrder(B);
        Word tauWord; appendRun(tauWord,1,m);
        bool hasOdd=false; Perm Operm=permId(); Word Oword;
        if(permParity(A)==1){ hasOdd=true; Operm=A; appendRun(Oword,0,1); }
        else if(permParity(B)==1){ hasOdd=true; Operm=B; appendRun(Oword,1,1); }
        vector<pair<bool,Word>> lines;
        if(expressAllTriple(A,B,tauWord,hasOdd,Operm,Oword,targets,lines)){ gB=B; gLines=lines; return true; }
    }
    return false;
}

static void printWord(const Word& w){
    if(w.empty()){ cout<<"0\n"; return; }
    vector<long long> exps;
    if(w[0].first==1) exps.push_back(0);
    for(auto &pr:w) exps.push_back(pr.second);
    cout<<exps.size();
    for(long long e:exps) cout<<" "<<e;
    cout<<"\n";
}

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    if(!(cin>>N)) return 0;
    int n=N;
    gA=permId(); for(int i=0;i<n;i++){ int x; cin>>x; gA.a[i]=x-1; }
    int k; cin>>k; vector<Perm> targets(k);
    for(int i=0;i<k;i++){ for(int j=0;j<n;j++){ int x; cin>>x; targets[i].a[j]=x-1; } }
    Perm A=gA;
    ORD[0]=permOrder(A);
    bool isId=true; for(int i=0;i<N;i++) if(A.a[i]!=i)isId=false;
    bool solved=false;
    if(isId){
        solveCyclic(A,targets,gB,gLines);
        solved=true;
    } else if(N<=4){
        solveSmall(A,targets,gB,gLines);
        solved=true;
    } else {
        vector<vector<int>> cycs; getCycles(A,cycs);
        int cnt1=0,cnt2=0,cnt3=0,cntOther=0;
        for(auto &c:cycs){ int l=c.size(); if(l==1)cnt1++; else if(l==2)cnt2++; else if(l==3)cnt3++; else cntOther++; }
        if(cnt2==1 && cnt1==N-2) solved=solveTrans(A,targets);
        else if(cnt3==1 && cnt1==N-3) solved=solvePure3(A,targets);
        else solved=solveGeneral(A,targets);
    }
    if(!solved){
        // extremely unlikely fallback: identity b, all -1
        gB=permId();
    }
    for(int i=0;i<n;i++) cout<<gB.a[i]+1<<(i+1==n?'\n':' ');
    for(int i=0;i<k;i++){
        if(i>=(int)gLines.size() || !gLines[i].first) cout<<"-1\n";
        else printWord(gLines[i].second);
    }
    return 0;
}
