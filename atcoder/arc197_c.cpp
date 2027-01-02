#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const int M = 5000000;
static const int BS = 256;                 // 每块 256 个数
static int nblk, nsup;
static vector<char> alive;
static vector<int> cb;                     // 每块存活数
static vector<int> cs;                     // 每超级块（256 块）存活数
static void kill(int x){
    if(!alive[x]) return;
    alive[x]=0;
    int b=(x-1)/BS, s=b/BS;
    cb[b]--; cs[s]--;
}
int main(){
    int Q; if(scanf("%d",&Q)!=1) return 0;
    nblk = M/BS + 2;
    nsup = nblk/BS + 2;
    alive.assign(M+2,1);
    cb.assign(nblk+2,0); cs.assign(nsup+2,0);
    for(int x=1;x<=M;x++){ cb[(x-1)/BS]++; cs[((x-1)/BS)/BS]++; }
    vector<char> done(1,0);
    set<int> seenA;
    string out; char buf[32];
    for(int qi=0;qi<Q;qi++){
        ll A; int B; scanf("%lld %d",&A,&B);
        if(A<=M && !seenA.count((int)A)){
            seenA.insert((int)A);
            for(ll x=A; x<=M; x+=A) kill((int)x);
        }
        // 找第 B 个存活数
        int s=0;
        while(cs[s] < B){ B -= cs[s]; s++; }
        int b0=s*BS, b=b0;
        while(cb[b] < B){ B -= cb[b]; b++; }
        int pos=b*BS+1;
        while(true){
            if(alive[pos]){ B--; if(B==0) break; }
            pos++;
        }
        int len=snprintf(buf,sizeof(buf),"%d\n",pos); out.append(buf,len);
        if(out.size()>1<<16){ fwrite(out.data(),1,out.size(),stdout); out.clear(); }
    }
    fwrite(out.data(),1,out.size(),stdout);
    return 0;
}
