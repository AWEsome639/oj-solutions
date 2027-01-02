#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; 
    if(scanf("%d",&N)!=1) return 0;
    string S; cin>>S;
    vector<long long> A(N+1);
    for(int i=0;i<=N;i++) scanf("%lld",&A[i]);
    long long k=1LL<<60;
    for(int i=1;i<=N;i++) k=min(k, llabs(A[i]-A[i-1]));
    if(k<1) k=1;
    string buf;
    buf.reserve((size_t)k*(N+1)*8+32);
    buf+=to_string(k); buf+='\n';
    vector<long long> row(N+1);
    for(long long j=0;j<k;j++){
        for(int i=0;i<=N;i++) row[i]=(A[i]+k-1-j)/k;
        for(int i=0;i<=N;i++){ if(i) buf+=' '; buf+=to_string(row[i]); }
        buf+='\n';
    }
    fwrite(buf.data(),1,buf.size(),stdout);
    return 0;
}
