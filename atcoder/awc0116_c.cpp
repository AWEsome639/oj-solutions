#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N;ll K;cin>>N>>K;vector<ll>H(N);for(auto&x:H)cin>>x;
 vector<int> t(max(N-1,0));
 for(int i=0;i<N-1;i++) t[i] = (H[i+1]>H[i])?1:((H[i+1]<H[i])?-1:0);
 int best=0;
 int i=0;
 while(i<N){
  int s=i;
  while(i<N-1 && t[i]!=0 && !(i>s && t[i-1]==-1 && t[i]==1)) i++;
  int b=i;
  // run [s,b]
  int p=s;
  for(int k=s;k<b;k++){ if(t[k]==1) p=k+1; else break; }
  int l=s;
  for(;l<=b;l++){
   ll mx,mn;
   if(l<=p){mx=H[p];mn=min(H[l],H[b]);}
   else{mx=H[l];mn=H[b];}
   if(mx-mn>=K)break;
  }
  if(l<=b) best=max(best,b-l+1);
  if(b>=N-1) break;
  if(t[b]==0) i=b+1; else i=b;
 }
 cout<<best<<endl;return 0;}
