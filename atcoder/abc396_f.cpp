#include <bits/stdc++.h>
using namespace std;
int main(){
 int N,M; scanf("%d %d",&N,&M);
 vector<int> A(N); for(int i=0;i<N;i++) scanf("%d",&A[i]);
 vector<long long> bit(M+2,0);
 auto add=[&](int i){ for(i++;i<=M+1;i+=i&-i) bit[i]++; };
 auto sum=[&](int i){ long long s=0; for(;i>0;i-=i&-i) s+=bit[i]; return s; };
 long long inv=0;
 for(int i=0;i<N;i++){ inv += i - sum(A[i]+1); add(A[i]); }
 vector<long long> up(M,0), down(M,0), cnt(M,0);
 for(int j=0;j<N;j++){ int v=A[j]; up[v] += j - cnt[v]; cnt[v]++; }
 fill(cnt.begin(),cnt.end(),0);
 for(int j=N-1;j>=0;j--){ int v=A[j]; down[v] += (N-1-j) - cnt[v]; cnt[v]++; }
 for(int k=0;k<M;k++){ printf("%lld\n", inv); int v=(M-1-k+M)%M; inv += up[v] - down[v]; }
 return 0;
}
