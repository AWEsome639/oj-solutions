#include <bits/stdc++.h>
using namespace std;
int main(){int N,M;cin>>N>>M;string S;cin>>S;
 const string W="ATCODER";const int L=7;
 if(N<L){cout<<0<<endl;return 0;}
 vector<pair<int,int>> blk;
 int i=0;
 while(i+L<=N){
  if(S.compare(i,L,W)==0){
   int st=i,c=0;
   while(i+L<=N && S.compare(i,L,W)==0){c++;i+=L;}
   blk.push_back({st,c});
  } else i++;
 }
 if(blk.empty()){cout<<0<<endl;return 0;}
 if(blk.size()==1 && blk[0].first==0 && blk[0].first+7*blk[0].second==N){
  int len=blk[0].second;
  if(M>=len-1)cout<<len<<endl;else cout<<min(len-1,M)<<endl;return 0;
 }
 int si=-1,ei=-1;
 for(size_t k=0;k<blk.size();k++){
  if(blk[k].first==0)si=(int)k;
  if(blk[k].first+7*blk[k].second==N)ei=(int)k;
 }
 long long ans=0;long long rem=M;
 if(si>=0){int k=min<long long>(rem,blk[si].second);ans+=k;rem-=k;}
 if(ei>=0&&ei!=si){int k=min<long long>(rem,blk[ei].second);ans+=k;rem-=k;}
 vector<int> mid;
 for(size_t k=0;k<blk.size();k++){if((int)k==si)continue;if((int)k==ei)continue;mid.push_back(blk[k].second);}
 sort(mid.rbegin(),mid.rend());
 vector<long long> pre(mid.size()+1,0);
 for(size_t k=0;k<mid.size();k++)pre[k+1]=pre[k]+mid[k];
 long long best=0;
 for(size_t g=0;g<pre.size();g++){
  long long r=rem-(long long)g;
  if(r<0)break;
  best=max(best,min(pre[g],r));
 }
 cout<<ans+best<<endl;return 0;}
