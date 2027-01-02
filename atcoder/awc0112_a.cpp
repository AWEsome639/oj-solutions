#include <bits/stdc++.h>
using namespace std;
int main(){int N,K;cin>>N>>K;int best=0,cur=0;
 for(int i=0;i<N;i++){int a;cin>>a;if(a>=K){cur++;best=max(best,cur);}else cur=0;}
 cout<<best<<endl;return 0;}
