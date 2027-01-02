#include <bits/stdc++.h>
using namespace std;
int main(){int N;long long K;cin>>N>>K;vector<long long>A(N);for(auto&x:A)cin>>x;
 sort(A.begin(),A.end());
 long long ans=0;
 for(int i=0;i<N;i++){
  if(K==0){int c=1;while(i+1<N&&A[i+1]==A[i]){c++;i++;}if(c>=2)ans+=c;}
  else{bool ok=false;
   auto it=lower_bound(A.begin(),A.end(),A[i]-K);if(it!=A.end()&&*it==A[i]-K)ok=true;
   it=lower_bound(A.begin(),A.end(),A[i]+K);if(it!=A.end()&&*it==A[i]+K)ok=true;
   if(ok)ans++;}
 }
 cout<<ans<<endl;return 0;}
