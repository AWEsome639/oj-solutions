#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; if(scanf("%d",&N)!=1) return 1;
    const int LIM=55555;
    vector<char> comp(LIM+1,0);
    vector<int> primes;
    for(int i=2;i<=LIM;i++){
        if(!comp[i]){ primes.push_back(i); for(long long j=1LL*i*i;j<=LIM;j+=i) comp[j]=1; }
    }
    vector<int> pick;
    for(int p:primes) if(p%5==1) pick.push_back(p);
    for(int i=0;i<N;i++){ if(i) printf(" "); printf("%d",pick[i]); }
    printf("\n");
    return 0;
}
