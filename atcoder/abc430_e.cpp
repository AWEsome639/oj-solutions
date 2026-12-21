#include <bits/stdc++.h>
using namespace std;
int main(){int T;if(scanf("%d",&T)!=1)return 0;string out;
 while(T--){string A,B;cin>>A>>B;int N=A.size();
   // kmp prefix function on B
   vector<int> pi(N,0);for(int i=1,j=0;i<N;i++){while(j>0&&B[i]!=B[j])j=pi[j-1];if(B[i]==B[j])j++;pi[i]=j;}
   int ans=-1;int j=0;
   for(int i=0;i<2*N-1;i++){char c=A[i<N?i:i-N];while(j>0&&c!=B[j])j=pi[j-1];if(c==B[j])j++;if(j==N){int start=i-N+1;if(start<N){ans=start;}break;}}
   char buf[16];snprintf(buf,16,"%d\n",ans);out+=buf;
 }
 fwrite(out.data(),1,out.size(),stdout);return 0;}
