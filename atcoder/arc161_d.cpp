#include <bits/stdc++.h>
using namespace std;
int main(){
    long long N,D; if(scanf("%lld %lld",&N,&D)!=2) return 0;
    if(N<2*D+1){ puts("No"); return 0; }
    puts("Yes");
    string out; out.reserve((size_t)D*N*14);
    char buf[64];
    for(long long d=1;d<=D;d++) for(long long i=0;i<N;i++){
        long long j=(i+d)%N;
        int len=snprintf(buf,sizeof(buf),"%lld %lld\n",i+1,j+1);
        out.append(buf,len);
    }
    fwrite(out.data(),1,out.size(),stdout);
    return 0;
}
