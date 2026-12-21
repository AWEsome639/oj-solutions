#include <bits/stdc++.h>
using namespace std;
int k; int val[6], wt[6];
int fact_[7]={1,1,2,6,24,120,720};
const int PW[6]={1,6,36,216,1296,7776};
struct Out{ array<int,6> c; double p; };
vector<Out> outs[6];
void genOut(int idx,int rem,array<int,6> &cur){
  if(idx==k){ if(rem!=0)return; int sum=0; for(int i=0;i<k;i++)sum+=cur[i];
    double p=(double)fact_[sum]; for(int i=0;i<k;i++){ p/=fact_[cur[i]]; p*=pow(wt[i]/6.0,cur[i]); }
    Out o; o.c=cur; o.p=p; outs[sum].push_back(o); return; }
  for(int x=0;x<=rem;x++){ cur[idx]=x; genOut(idx+1,rem-x,cur); } cur[idx]=0;
}
double bestSub(const array<int,6>& m,int idx,int addKey,const vector<double>& F,int baseKey){
  if(idx==k) return F[baseKey+addKey];
  double best=-1; for(int x=0;x<=m[idx];x++){ double v=bestSub(m,idx+1,addKey+x*PW[idx],F,baseKey); if(v>best)best=v; }
  return best;
}
int main(){int A[6];for(int i=0;i<6;i++)scanf("%d",&A[i]);
 // distinct values
 vector<int> vs;
 for(int i=0;i<6;i++){ bool f=false; for(int j=0;j<(int)vs.size();j++) if(vs[j]==A[i]) f=true; if(!f) vs.push_back(A[i]); }
 k=vs.size(); for(int i=0;i<k;i++){ val[i]=vs[i]; wt[i]=0; for(int j=0;j<6;j++) if(A[j]==val[i]) wt[i]++; }
 array<int,6> cur; cur.fill(0); for(int r=0;r<=5;r++) genOut(0,r,cur);
 int SZ=1; for(int i=0;i<k;i++) SZ*=6;
 vector<double> E3(SZ,0), E2(SZ,0);
 vector<array<int,6>> states; vector<int> keys;
 for(int key=0;key<SZ;key++){ int t=key,sum=0; array<int,6> c; c.fill(0); for(int i=0;i<k;i++){ c[i]=t%6; t/=6; sum+=c[i]; } if(sum<=5){ states.push_back(c); keys.push_back(key); } }
 for(size_t si=0;si<states.size();si++){ auto& c=states[si]; int key=keys[si]; int s=0; for(int i=0;i<k;i++)s+=c[i]; int r=5-s;
   double e=0; for(auto&o:outs[r]){ double g=0; for(int i=0;i<k;i++){ double t=(double)(c[i]+o.c[i])*val[i]; if(t>g)g=t; } e+=o.p*g; } E3[key]=e; }
 for(size_t si=0;si<states.size();si++){ auto& c=states[si]; int key=keys[si]; int s=0; for(int i=0;i<k;i++)s+=c[i]; int r=5-s;
   double e=0; for(auto&o:outs[r]){ double best=bestSub(o.c,0,0,E3,key); e+=o.p*best; } E2[key]=e; }
 double ans=0; for(auto&o:outs[5]){ double best=bestSub(o.c,0,0,E2,0); ans+=o.p*best; }
 printf("%.12f\n",ans); return 0;}
