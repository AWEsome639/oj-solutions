#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
static const int MAXPOW = 200005;

struct Block { int off, len, start; ull h; };
struct Segment {
    int len;
    vector<Block> blocks;
    int kmpBlock;
    vector<int> pi;
};

int main(){
    static char pbuf[200005], sbuf[200005];
    if(scanf("%s", pbuf)!=1) return 0;
    string pat(pbuf);
    int plen=(int)pat.size();
    int n;
    if(scanf("%d",&n)!=1) return 0;
    const ull BASE = 1000003ULL;
    vector<ull> powB(MAXPOW+1), hp(plen+1,0);
    powB[0]=1;
    for(int i=1;i<=MAXPOW;i++) powB[i]=powB[i-1]*BASE;
    for(int i=0;i<plen;i++) hp[i+1]=hp[i]*BASE + (unsigned char)pat[i]+1;
    auto getPatHash=[&](int l,int r)->ull{ return hp[r]-hp[l]*powB[r-l]; };

    vector<Segment> segs;
    {
        int start=0;
        for(int i=0;i<=plen;i++){
            if(i==plen || pat[i]=='*'){
                Segment seg;
                seg.len=i-start;
                seg.kmpBlock=-1;
                int j=start;
                while(j<i){
                    if(pat[j]=='?'){ j++; continue; }
                    int k=j;
                    while(k<i && pat[k]!='?') k++;
                    Block b; b.off=j-start; b.len=k-j; b.start=j;
                    b.h=getPatHash(j,k);
                    seg.blocks.push_back(b);
                    j=k;
                }
                if(!seg.blocks.empty()){
                    int best=0;
                    for(int t=1;t<(int)seg.blocks.size();t++)
                        if(seg.blocks[t].len > seg.blocks[best].len) best=t;
                    seg.kmpBlock=best;
                    int bs=seg.blocks[best].start;
                    int bl=seg.blocks[best].len;
                    seg.pi.assign(bl,0);
                    for(int t=1;t<bl;t++){
                        int k=seg.pi[t-1];
                        while(k>0 && pat[bs+t]!=pat[bs+k]) k=seg.pi[k-1];
                        if(pat[bs+t]==pat[bs+k]) k++;
                        seg.pi[t]=k;
                    }
                }
                segs.push_back(std::move(seg));
                start=i+1;
            }
        }
    }
    int K=(int)segs.size()-1;
    bool useStar = (K>=1);
    vector<ull> hs(MAXPOW+5);
    for(int qi=0; qi<n; qi++){
        if(scanf("%s", sbuf)!=1) break;
        const char *sp=sbuf;
        int slen=(int)strlen(sbuf);
        bool ok=true;
        if(!useStar){
            if(slen!=plen) ok=false;
            else {
                for(int i=0;i<plen;i++){
                    if(pat[i]!='?' && pat[i]!=sp[i]){ ok=false; break; }
                }
            }
            puts(ok?"YES":"NO");
            continue;
        }
        int pos=0, limit=slen;
        const Segment &pre=segs[0];
        if(pre.len>slen) ok=false;
        else {
            for(int t=0;t<pre.len;t++){
                char c=pat[t];
                if(c!='?' && c!=sp[t]){ ok=false; break; }
            }
            pos=pre.len;
        }
        const Segment &suf=segs[K];
        if(ok){
            if(suf.len>slen) ok=false;
            else {
                limit=slen-suf.len;
                if(pos>limit) ok=false;
                else if(suf.len>0){
                    int ps=slen-suf.len;
                    int pstart=plen-suf.len;
                    for(int t=0;t<suf.len;t++){
                        char c=pat[pstart+t];
                        if(c!='?' && c!=sp[ps+t]){ ok=false; break; }
                    }
                }
            }
        }
        if(ok){
            hs[0]=0;
            for(int i=0;i<slen;i++) hs[i+1]=hs[i]*BASE + (unsigned char)sp[i]+1;
            for(int si=1; si<K && ok; si++){
                const Segment &seg=segs[si];
                if(seg.len==0) continue;
                if(pos + seg.len > limit){ ok=false; break; }
                if(seg.blocks.empty()){
                    pos += seg.len;
                    continue;
                }
                int bi=seg.kmpBlock;
                const Block &bk=seg.blocks[bi];
                int jmax = limit - seg.len;
                int pstart = pos + bk.off;
                int pmax = jmax + bk.off;
                int bl=bk.len;
                int scanEnd = pmax + bl - 1;
                if(scanEnd >= slen) scanEnd = slen-1;
                if(scanEnd - pstart + 1 < bl){ ok=false; break; }
                int bs=bk.start;
                const vector<int> &pi=seg.pi;
                int match=0;
                int found=-1;
                for(int i=pstart; i<=scanEnd; i++){
                    char c=sp[i];
                    while(match>0 && c!=pat[bs+match]) match=pi[match-1];
                    if(c==pat[bs+match]) match++;
                    if(match==bl){
                        int occStart = i-bl+1;
                        int j = occStart - bk.off;
                        if(j>=pos && j<=jmax){
                            // verify other blocks by hash then memcmp
                            bool good=true;
                            for(int t=0;t<(int)seg.blocks.size();t++){
                                if(t==bi) continue;
                                const Block &bb=seg.blocks[t];
                                ull hh=hs[j+bb.off+bb.len]-hs[j+bb.off]*powB[bb.len];
                                if(hh!=bb.h){ good=false; break; }
                            }
                            if(good){
                                for(int t=0;t<(int)seg.blocks.size();t++){
                                    const Block &bb=seg.blocks[t];
                                    if(memcmp(sp+j+bb.off, pat.data()+bb.start, bb.len)!=0){ good=false; break; }
                                }
                            }
                            if(good){ found=j; break; }
                        }
                        match=pi[match-1];
                    }
                }
                if(found<0){ ok=false; break; }
                pos = found + seg.len;
            }
        }
        puts(ok?"YES":"NO");
    }
    return 0;
}
