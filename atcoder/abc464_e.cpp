#include <bits/stdc++.h>
using namespace std;
int main(){
    int H,W,Q; if(scanf("%d %d %d",&H,&W,&Q)!=3) return 0;
    vector<int> R(Q),Cq(Q); vector<char> X(Q);
    for(int i=0;i<Q;i++){ char buf[4]; scanf("%d %d %s",&R[i],&Cq[i],buf); X[i]=buf[0]; }
    vector<string> grid(H,string(W,'A'));
    vector<int> w(H,0);
    for(int qi=Q-1;qi>=0;qi--){
        int Rr=R[qi], Cc=Cq[qi]; char x=X[qi];
        int lo=0,hi=Rr-1,t=-1;
        while(lo<=hi){ int mid=(lo+hi)/2; if(w[mid]>=Cc){t=mid;lo=mid+1;} else hi=mid-1; }
        for(int i=t+1;i<Rr;i++){
            for(int j=w[i];j<Cc;j++) grid[i][j]=x;
            w[i]=Cc;
        }
    }
    for(int i=0;i<H;i++) printf("%s\n",grid[i].c_str());
    return 0;
}
