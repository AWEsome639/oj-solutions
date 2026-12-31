#include <bits/stdc++.h>
using namespace std;
char S[200005];
int main(){
    int N; scanf("%d",&N); scanf("%s",S+1);
    vector<long long> W(N+1,0);
    for(int k=1;k<=N;k++) W[k]=W[k-1]+(long long)k*(S[k]-'0');
    vector<long long> coef(N,0);
    for(int t=0;t<N;t++) coef[t]=W[N-t];
    vector<int> out;
    long long carry=0;
    for(int t=0;t<N;t++){
        long long v=coef[t]+carry;
        out.push_back(v%10); carry=v/10;
    }
    while(carry){ out.push_back(carry%10); carry/=10; }
    for(int i=(int)out.size()-1;i>=0;i--) printf("%d",out[i]);
    printf("\n");
    return 0;
}
