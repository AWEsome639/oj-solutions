#include <bits/stdc++.h>
using namespace std;
int main(){
    long long N,H; if(!(cin>>N>>H)) return 0;
    long long A,B,C,D,E; cin>>A>>B>>C>>D>>E;
    long long best=LLONG_MAX;
    for(long long a=0;a<=N;a++){
        long long R=N*E-H-a*(B+E);
        long long c=0;
        if(R>=0) c=R/(D+E)+1;
        if(a+c<=N){ long long cost=a*A+c*C; if(cost<best) best=cost; }
    }
    cout<<best<<endl;
    return 0;
}
