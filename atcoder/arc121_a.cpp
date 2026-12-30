#include <cstdio>
#include <algorithm>
using namespace std;
long long x[200005], y[200005];
int main(){
    int n; if(scanf("%d",&n)!=1) return 0;
    for(int i=0;i<n;i++) scanf("%lld %lld",&x[i],&y[i]);
    int cand[10]; int nc=0;
    long long bv[4][2]; int bi[4][2];
    for(int idx=0;idx<4;idx++){
        bv[idx][0]=bv[idx][1]=-4000000000000000000LL;
        bi[idx][0]=bi[idx][1]=-1;
        for(int i=0;i<n;i++){
            long long v;
            if(idx==0) v=x[i]; else if(idx==1) v=-x[i]; else if(idx==2) v=y[i]; else v=-y[i];
            if(v>bv[idx][0]){
                bv[idx][1]=bv[idx][0]; bi[idx][1]=bi[idx][0];
                bv[idx][0]=v; bi[idx][0]=i;
            } else if(v>bv[idx][1]){ bv[idx][1]=v; bi[idx][1]=i; }
        }
        for(int j=0;j<2;j++){
            int id=bi[idx][j];
            if(id<0) continue;
            bool dup=false;
            for(int k=0;k<nc;k++) if(cand[k]==id) dup=true;
            if(!dup && nc<10) cand[nc++]=id;
        }
    }
    long long ds[100]; int nd=0;
    for(int i=0;i<nc;i++) for(int j=i+1;j<nc;j++){
        long long dx=x[cand[i]]-x[cand[j]]; if(dx<0) dx=-dx;
        long long dy=y[cand[i]]-y[cand[j]]; if(dy<0) dy=-dy;
        ds[nd++] = dx>dy?dx:dy;
    }
    sort(ds,ds+nd);
    printf("%lld\n", ds[nd-2]);
    return 0;
}
