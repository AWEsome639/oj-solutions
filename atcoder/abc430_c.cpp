#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N,A,B;scanf("%d %d %d",&N,&A,&B);string S;cin>>S;vector<int> pa,pb;for(int i=0;i<N;i++){if(S[i]=='a')pa.push_back(i+1);else pb.push_back(i+1);}
 ll ans=0;int na=pa.size(),nb=pb.size();
 for(int l=1;l<=N;l++){int ia=lower_bound(pa.begin(),pa.end(),l)-pa.begin();int ib=lower_bound(pb.begin(),pb.end(),l)-pb.begin();
   if(ia+A-1>=na) break;int rmin=pa[ia+A-1];int rmax=(ib+B-1<nb)?pb[ib+B-1]-1:N;
   if(rmax>=rmin)ans+=rmax-rmin+1;}
 printf("%lld\n",ans);return 0;}
