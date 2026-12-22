#include <bits/stdc++.h>
using namespace std;
static int len_[1000001];
int main(){len_[1]=1;vector<long long> path;for(int n=2;n<=1000000;n++){if(len_[n])continue;path.clear();long long x=n;while(x>1000000||len_[(int)x]==0){path.push_back(x);x=(x&1)?(3*x+1):(x>>1);}int l=len_[(int)x];for(int t=(int)path.size()-1;t>=0;t--){l++;if(path[t]<=1000000)len_[(int)path[t]]=l;}}
 int SZ=1;while(SZ<1000000)SZ<<=1;vector<int> seg(2*SZ,0);for(int i=1;i<=1000000;i++)seg[SZ+i-1]=len_[i];for(int i=SZ-1;i>=1;i--)seg[i]=max(seg[2*i],seg[2*i+1]);
 int a,b;while(scanf("%d %d",&a,&b)==2){int lo=min(a,b),hi=max(a,b);int l=lo-1+SZ,r=hi-1+SZ;int mx=0;while(l<=r){if(l&1)mx=max(mx,seg[l++]);if(!(r&1))mx=max(mx,seg[r--]);l>>=1;r>>=1;}printf("%d %d %d\n",a,b,mx);}return 0;}
