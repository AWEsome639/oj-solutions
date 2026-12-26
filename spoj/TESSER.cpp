#include <bits/stdc++.h>
using namespace std;
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int N; scanf("%d",&N);
        vector<long long> a(N);
        for(int i=0;i<N;i++) scanf("%lld",&a[i]);
        string D; D.reserve(N-1);
        for(int i=0;i+1<N;i++){
            if(a[i+1]>a[i]) D.push_back('G');
            else if(a[i+1]<a[i]) D.push_back('L');
            else D.push_back('E');
        }
        char pbuf[100005];
        scanf("%s", pbuf);
        string P=pbuf;
        int m=P.size();
        vector<int> pi(m,0);
        for(int i=1;i<m;i++){
            int j=pi[i-1];
            while(j>0 && P[i]!=P[j]) j=pi[j-1];
            if(P[i]==P[j]) j++;
            pi[i]=j;
        }
        int j=0; bool found=false;
        for(char c: D){
            while(j>0 && c!=P[j]) j=pi[j-1];
            if(c==P[j]) j++;
            if(j==m){ found=true; break; }
        }
        printf("%s\n", found?"YES":"NO");
    }
    return 0;
}
