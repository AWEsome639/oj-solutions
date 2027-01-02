#include <bits/stdc++.h>
using namespace std;
int main(){int N,K;if(scanf("%d %d",&N,&K)!=2)return 0;
 vector<long long>a(N);for(int i=0;i<N;i++)scanf("%lld",&a[i]);
 vector<long long>v=a;sort(v.begin(),v.end());v.erase(unique(v.begin(),v.end()),v.end());
 int M=v.size();
 vector<int>id(N);for(int i=0;i<N;i++)id[i]=lower_bound(v.begin(),v.end(),a[i])-v.begin();
 vector<int>cnt(M,0);int kinds=0,best=0,l=0;
 for(int r=0;r<N;r++){
   if(cnt[id[r]]++==0)kinds++;
   while(kinds>K){if(--cnt[id[l]]==0)kinds--;l++;}
   best=max(best,r-l+1);
 }
 printf("%d\n",best);return 0;}
