#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int H,W;ll K;if(scanf("%d %d %lld",&H,&W,&K)!=3)return 0;vector<string>S(H);for(int i=0;i<H;i++)cin>>S[i];
 vector<vector<int>> g(H, vector<int>(W));
 for(int i=0;i<H;i++)for(int j=0;j<W;j++)g[i][j]=S[i][j]-'0';
 if(H>W){ // transpose so H<=W
   vector<vector<int>> t(W, vector<int>(H));
   for(int i=0;i<H;i++)for(int j=0;j<W;j++)t[j][i]=g[i][j];
   g.swap(t); swap(H,W);
 }
 auto cntle=[&](const vector<int>& col,ll K)->ll{ // count subarrays sum <=K
   if(K<0)return 0;ll res=0;int l=0;ll s=0;for(int r=0;r<W;r++){s+=col[r];while(s>K&&l<=r){s-=col[l];l++;}res+=r-l+1;}return res;};
 ll ans=0;vector<int> col(W);
 for(int r1=0;r1<H;r1++){fill(col.begin(),col.end(),0);
   for(int r2=r1;r2<H;r2++){for(int j=0;j<W;j++)col[j]+=g[r2][j];
     ans+=cntle(col,K)-cntle(col,K-1);
   }
 }
 printf("%lld\n",ans);return 0;}
