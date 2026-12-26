#include <bits/stdc++.h>
using namespace std;
int main(){
    long long K; string S;
    while(cin >> K >> S){
        if(K==-1) break;
        long long n=S.size();
        if(K<n){ printf("0\n"); continue; }
        vector<int> pi(n,0);
        for(long long i=1;i<n;i++){
            int j=pi[i-1];
            while(j>0 && S[i]!=S[j]) j=pi[j-1];
            if(S[i]==S[j]) j++;
            pi[i]=j;
        }
        long long p = n - pi[n-1];
        long long ans = 1 + (K - n) / p;
        printf("%lld\n", ans);
    }
    return 0;
}
