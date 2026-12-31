#include <bits/stdc++.h>
using namespace std;

static int N;
static vector<vector<int> > seq;
static vector<vector<int> > runlen; /* runlen[i][p] = length of constant run from p */

/* the merge greedy: always take the head of the sequence whose remaining suffix
   is smallest under the order of infinite repetitions (X^w vs Y^w)             */
static inline bool om_less(int a,int p,int b,int q){
    const int *A=&seq[a][p]; int la=(int)seq[a].size()-p;
    const int *B=&seq[b][q]; int lb=(int)seq[b].size()-q;
    bool ca=(runlen[a][p]>=la), cb=(runlen[b][q]>=lb);
    if(ca&&cb) return A[0]<B[0];
    if(ca){
        int v=A[0];
        for(int t=0;t<lb;t++) if(B[t]!=v) return v<B[t];
        return false;
    }
    if(cb){
        int v=B[0];
        for(int t=0;t<la;t++) if(A[t]!=v) return A[t]<v;
        return false;
    }
    int g=std::__gcd(la,lb);
    long long lim=(long long)la+lb-g;   /* a mismatch must show up before this */
    int ia=0,ib=0;
    long long t=0;
    while(t<lim){
        long long rest=lim-t;
        if(rest>=(long long)g){
            if(memcmp(A+ia,B+ib,(size_t)g*sizeof(int))!=0){
                int d=0; while(A[ia+d]==B[ib+d]) d++;
                return A[ia+d]<B[ib+d];
            }
            ia+=g; if(ia>=la) ia-=la;
            ib+=g; if(ib>=lb) ib-=lb;
            t+=g;
        } else {
            int blk=(int)rest;
            for(int d=0;d<blk;d++) if(A[ia+d]!=B[ib+d]) return A[ia+d]<B[ib+d];
            t+=blk;
        }
    }
    return false;                       /* same infinite word */
}

int main(){
    if(scanf("%d",&N)!=1) return 0;
    seq.assign(N,vector<int>());
    runlen.assign(N,vector<int>());
    long long total=0;
    for(int i=0;i<N;i++){
        int L; if(scanf("%d",&L)!=1) return 0;
        seq[i].resize(L);
        for(int j=0;j<L;j++) scanf("%d",&seq[i][j]);
        runlen[i].assign(L,1);
        for(int j=L-2;j>=0;j--) runlen[i][j]=(seq[i][j]==seq[i][j+1])?runlen[i][j+1]+1:1;
        total+=L;
    }
    vector<pair<int,int> > h; h.reserve(N);
    for(int i=0;i<N;i++) if(!seq[i].empty()) h.push_back(make_pair(i,0));
    for(int i=(int)h.size()/2-1;i>=0;i--){
        int cur=i;
        while(true){
            int l=2*cur+1,r=l+1,best=cur;
            if(l<(int)h.size()&&om_less(h[l].first,h[l].second,h[best].first,h[best].second)) best=l;
            if(r<(int)h.size()&&om_less(h[r].first,h[r].second,h[best].first,h[best].second)) best=r;
            if(best==cur) break;
            swap(h[cur],h[best]); cur=best;
        }
    }
    string out; out.reserve((size_t)total*12);
    char buf[16];
    for(long long t=0;t<total;t++){
        if(h.empty()) break;
        int a=h[0].first,p=h[0].second;
        if(t) out+=' ';
        sprintf(buf,"%d",seq[a][p]); out+=buf;
        if(p+1<(int)seq[a].size()) h[0]=make_pair(a,p+1);
        else { h[0]=h.back(); h.pop_back(); if(h.empty()) break; }
        int cur=0;
        while(true){
            int l=2*cur+1,r=l+1,best=cur;
            if(l<(int)h.size()&&om_less(h[l].first,h[l].second,h[best].first,h[best].second)) best=l;
            if(r<(int)h.size()&&om_less(h[r].first,h[r].second,h[best].first,h[best].second)) best=r;
            if(best==cur) break;
            swap(h[cur],h[best]); cur=best;
        }
    }
    printf("%s\n",out.c_str());
    return 0;
}
