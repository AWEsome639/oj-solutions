#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
static const int PR[31]={2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,73,79,83,89,97,101,103,107,109,113,127};
static ull N; static int KMAX[31];
static ull T; static int CAP; static vector<ull> col; static bool capped;
// max completion bound: cur * p^(k) saturated
static inline bool canReach(ull cur,int i,int k){
    if(i<0||k<=0) return cur>=T;
    ull b=cur; int p=PR[i];
    for(int t=0;t<k;t++){ if(b>(ull)4e18/p) { return true; } b*=p; }
    return b>=T;
}
static void rec(int i, ull cur, int c, int j){
    if(cur>1){ if(cur>=T){ col.push_back(cur); if((int)col.size()>CAP){ capped=true; return; } } }
    for(int t=i;t>=0;t--){
        int nj = (j<0)? t : j;
        int lim = (nj<0)?60:KMAX[nj];
        ull ncur=cur;
        for(int e=1;;e++){
            if(c+e>lim) break;
            if(ncur > N/PR[t]) break;
            ncur*=(ull)PR[t];
            int rem = lim-(c+e);
            if(!canReach(ncur, t-1, rem)) continue;
            rec(t-1, ncur, c+e, nj);
            if(capped) return;
        }
    }
}
int main(){
    ull Kin;
    if(scanf("%llu %llu",&N,&Kin)!=2) return 0;
    int K=(int)Kin;
    // KMAX[j] = max k with PR[j]^k <= N
    for(int j=0;j<31;j++){ int k=0; ull p=1; while(p<=N/PR[j]){ p*=PR[j]; k++; } KMAX[j]=k; }
    if(K==1){
        // largest valid number
        ull best=0;
        for(int j=0;j<31;j++){ ull p=1; for(int k=1;k<=KMAX[j];k++){ p*=PR[j]; } if(p>best) best=p; }
        // but mixed numbers can be larger? no: max prime P, count<=KMAX[P] => M <= P^KMAX[P]
        printf("%llu\n",best); return 0;
    }
    T=N; CAP=6000000;
    vector<ull> bestv;
    ull Tina=1;
    // exponential descent
    for(int iter=0;iter<80;iter++){
        col.clear(); capped=false;
        rec(30,1,0,-1);
        if(!capped){
            if((int)col.size()>=K){
                nth_element(col.begin(), col.begin()+(K-1), col.end(), greater<ull>());
                printf("%llu\n",col[K-1]); return 0;
            } else {
                Tina=T;
                if(T<=1){ printf("%llu\n", (ull)0); return 0; }
                T=T/2;
            }
        } else {
            // T too small: move up between T and Tina
            ull mid=T+(Tina-T)/2; if(mid<=T) mid=T+1;
            T=mid;
            if(T>=Tina){ T=Tina; }
        }
    }
    printf("%llu\n",col.empty()?0:col[0]);
    return 0;
}
