#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){ll H,W;int N;if(scanf("%lld %lld %d",&H,&W,&N)!=3)return 0;vector<ll> h(N),w(N);for(int i=0;i<N;i++)scanf("%lld %lld",&h[i],&w[i]);
 vector<int> oh(N),ow(N);for(int i=0;i<N;i++){oh[i]=ow[i]=i;}
 sort(oh.begin(),oh.end(),[&](int a,int b){return h[a]>h[b];});
 sort(ow.begin(),ow.end(),[&](int a,int b){return w[a]>w[b];});
 vector<int> used(N,0);vector<ll> ansx(N),ansy(N);ll ch=H,cw=W;int ih=0,iw=0;
 for(int rem=N;rem>0;rem--){
  while(used[oh[ih]])ih++;
  while(used[ow[iw]])iw++;
  int i=(h[oh[ih]]==ch)?oh[ih]:ow[iw];
  ansx[i]=ch-h[i]+1;ansy[i]=cw-w[i]+1;used[i]=1;
  if(h[i]==ch)cw-=w[i];else ch-=h[i];
 }
 for(int i=0;i<N;i++)printf("%lld %lld\n",ansx[i],ansy[i]);return 0;}
