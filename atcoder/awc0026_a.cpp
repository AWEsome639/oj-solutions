#include <bits/stdc++.h>
using namespace std;
int main(){int N,K;if(scanf("%d %d",&N,&K)!=2)return 0;vector<long long>A(N+1);for(int i=1;i<=N;i++)scanf("%lld",&A[i]);string out;for(int i=K;i<=N;i+=K){out+=to_string(A[i]);out+=' ';}if(!out.empty())out.back()='\n';else out="\n";fputs(out.c_str(),stdout);return 0;}