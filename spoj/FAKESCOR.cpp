#include <cstdio>
#include <cstring>
#include <algorithm>

static int rs[90], cs[90];
static int tmpc[90];
static int pcnt[95], psumSmall[95];
static int T, P;

// Gale-Ryser check for rows (from 'start' to T-1) with all P columns available
static int grCheck(int start, int* c){
    int totalC=0;
    for(int j=0;j<P;j++) totalC+=c[j];
    int totalR=0;
    for(int i=start;i<T;i++) totalR+=rs[i];
    if(totalC!=totalR) return 0;
    // histogram of row sums
    for(int k=0;k<=P+1;k++) pcnt[k]=0;
    for(int i=start;i<T;i++) pcnt[rs[i]]++;
    // bound(k) = sum_i min(r_i,k)
    // compute prefix counts and tail counts
    static int tailc[95];
    for(int k=0;k<=P+1;k++) tailc[k]=0;
    for(int k=P;k>=0;k--) tailc[k]=tailc[k+1]+pcnt[k];
    static long long pref[95];
    pref[0]=0;
    for(int j=0;j<P;j++) pref[j+1]=pref[j]+tmpc[j];
    int running=0; // sum of r_i for r_i <= k
    for(int k=1;k<=P;k++){
        running += k*pcnt[k];
        long long bound = (long long)running + (long long)k*tailc[k+1];
        if(pref[k]>bound) return 0;
    }
    return 1;
}

static int feasible(int cur, int col){
    for(int j=0;j<P;j++) tmpc[j]=cs[j];
    if(cur>=T){
        for(int j=0;j<P;j++) if(tmpc[j]!=0) return 0;
        return 1;
    }
    int r=rs[cur];
    if(r<0) return 0;
    // pick the r largest column sums among columns col..P-1
    static int idx[90];
    int m=0;
    for(int j=col;j<P;j++){
        if(tmpc[j]<=0) continue;
        idx[m++]=j;
    }
    if(m<r) return 0;
    for(int a=1;a<m;a++){
        int v=idx[a], b=a-1;
        while(b>=0 && tmpc[idx[b]]<tmpc[v]){
            idx[b+1]=idx[b]; b--;
        }
        idx[b+1]=v;
    }
    for(int a=0;a<r;a++) tmpc[idx[a]]--;
    // sort descending for Gale-Ryser
    std::sort(tmpc, tmpc+P, std::greater<int>());
    return grCheck(cur+1, tmpc);
}

int main(){
    static char out[90][90];
    while(scanf("%d %d",&T,&P)==2){
        if(T==0&&P==0) break;
        for(int i=0;i<T;i++) scanf("%d",&rs[i]);
        for(int j=0;j<P;j++) scanf("%d",&cs[j]);
        int possible=1;
        if(!feasible(0,0)) possible=0;
        if(possible){
            for(int i=0;i<T&&possible;i++){
                for(int j=0;j<P&&possible;j++){
                    if(feasible(i,j+1)){
                        out[i][j]='N';
                    } else {
                        if(rs[i]<=0||cs[j]<=0){possible=0;break;}
                        rs[i]--; cs[j]--;
                        if(!feasible(i,j+1)){possible=0;break;}
                        out[i][j]='Y';
                    }
                }
                if(possible && rs[i]!=0) possible=0;
            }
            if(possible){
                for(int j=0;j<P;j++) if(cs[j]!=0) possible=0;
            }
        }
        if(!possible) printf("Impossible\n");
        else {
            for(int i=0;i<T;i++){ out[i][P]=0; printf("%s\n", out[i]); }
        }
        printf("\n");
    }
    return 0;
}
