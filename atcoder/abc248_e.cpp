#include <bits/stdc++.h>
#include <numeric>
using namespace std;
typedef long long ll;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int N, K;
    if(!(cin>>N>>K)) return 0;
    vector<ll> X(N), Y(N);
    for(int i=0;i<N;i++) cin>>X[i]>>Y[i];
    if(K==1){ cout<<"Infinity\n"; return 0; }
    map<array<ll,3>, int> cnt;
    for(int i=0;i<N;i++) for(int j=i+1;j<N;j++){
        ll A = Y[j]-Y[i], B = X[i]-X[j];
        ll C = -(A*X[i] + B*Y[i]);
        ll g = std::gcd(std::gcd(llabs(A), llabs(B)), llabs(C));
        A/=g; B/=g; C/=g;
        if(A<0 || (A==0 && B<0)){ A=-A; B=-B; C=-C; }
        cnt[{A,B,C}]++;
    }
    long long ans = 0;
    for(auto &kv: cnt){
        long long p = kv.second;
        long long m = (1 + (long long)llround(sqrt((double)(1+8*p))))/2;
        while(m*(m-1)/2 > p) m--;
        while((m+1)*m/2 <= p) m++;
        if(m>=K) ans++;
    }
    cout<<ans<<"\n";
    return 0;
}
