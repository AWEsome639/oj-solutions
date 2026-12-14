#include <bits/stdc++.h>
using namespace std;
// NOI2007 currency exchange.
// dp[i] = max money after day i. Buying on day j with dp[j] gives line
//   y = (dp[j]*R[j]/(R[j]*A[j]+B[j])) * x + dp[j]/(R[j]*A[j]+B[j])
// queried at x = A[i]/B[i], then multiplied by B[i].
// Discrete Li Chao over sorted query coordinates WITHOUT epsilon deduplication
// (the old code merged coordinates within 1e-12 absolute; on large tests this
// evaluated a query at a far representative coordinate and inflated answers).
// Iterative Li Chao for speed.
int n;
static vector<double> P, K, H;
static vector<int> T;
int main(){
    double S;
    if(scanf("%d %lf",&n,&S)!=2) return 0;
    vector<double> A(n+1),B(n+1),R(n+1),X(n+1);
    for(int i=1;i<=n;i++){
        scanf("%lf %lf %lf",&A[i],&B[i],&R[i]);
        X[i]=A[i]/B[i];
    }
    P.assign(n+1,0.0);
    for(int i=1;i<=n;i++) P[i]=X[i];
    sort(P.begin()+1,P.end());
    K.assign(4*n+10,0.0); H.assign(4*n+10,0.0); T.assign(4*n+10,0);
    double *pk=K.data(), *ph=H.data(), *pp=P.data();
    int *pt=T.data();
    double dp=S;
    for(int i=1;i<=n;i++){
        int pos=(int)(lower_bound(P.begin()+1,P.end(),X[i])-P.begin());
        // iterative query
        int node=1,l=1,r=n;
        double best=-1e300;
        while(true){
            double v=pk[pt[node]]*pp[pos]+ph[pt[node]];
            if(v>best) best=v;
            if(l==r) break;
            int mid=(l+r)>>1;
            if(pos<=mid){ node<<=1; r=mid; }
            else { node=node<<1|1; l=mid+1; }
        }
        double cand=best*B[i];
        if(cand>dp) dp=cand;
        double denom=R[i]*A[i]+B[i];
        pk[i]=dp*R[i]/denom;
        ph[i]=dp/denom;
        // insert line i iteratively
        int x=i;
        node=1; l=1; r=n;
        while(true){
            int mid=(l+r)>>1;
            double xm=pk[x]*pp[mid]+ph[x];
            double tm=pk[pt[node]]*pp[mid]+ph[pt[node]];
            if(xm>tm){ int tmp=pt[node]; pt[node]=x; x=tmp; }
            if(l==r) break;
            double xl=pk[x]*pp[l]+ph[x];
            double tl=pk[pt[node]]*pp[l]+ph[pt[node]];
            if(xl>tl){ node<<=1; r=mid; continue; }
            double xr=pk[x]*pp[r]+ph[x];
            double tr=pk[pt[node]]*pp[r]+ph[pt[node]];
            if(xr>tr){ node=node<<1|1; l=mid+1; continue; }
            break;
        }
    }
    printf("%.3f\n",dp);
    return 0;
}
