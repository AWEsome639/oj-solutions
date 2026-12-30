#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
int N; vector<long long> A,B; vector<int> ord; vector<int> bit;
void upd(int i,int v){ for(;i<=N;i+=i&-i) bit[i]+=v; }
int qry(int i){ int s=0; for(;i>0;i-=i&-i) s+=bit[i]; return s; }
int main(){
    while(scanf("%d",&N)==1){
        A.resize(N); B.resize(N); ord.resize(N);
        vector<long long> bs; bs.reserve(N);
        for(int i=0;i<N;i++){ scanf("%lld %lld",&A[i],&B[i]); bs.push_back(B[i]); ord[i]=i; }
        sort(bs.begin(),bs.end()); bs.erase(unique(bs.begin(),bs.end()),bs.end());
        sort(ord.begin(),ord.end(),[&](int x,int y){ if(A[x]!=A[y]) return A[x]<A[y]; if(B[x]!=B[y]) return B[x]<B[y]; return x<y; });
        bit.assign(N+2,0);
        vector<int> ans(N,0);
        int total=0;
        for(int i=0;i<N;){
            int j=i; while(j<N && A[ord[j]]==A[ord[i]]) j++;
            // same-A group sorted by B asc; for each, count B' > B within group, plus BIT suffix >= B
            int k=i;
            while(k<j){
                int m=k; while(m<j && B[ord[m]]==B[ord[k]]) m++;
                for(int p=k;p<m;p++){
                    int bi=(int)(lower_bound(bs.begin(),bs.end(),B[ord[p]])-bs.begin())+1;
                    int ge = total - qry(bi-1);          // A'<A, B'>=B
                    int gt = j-m;                        // same A, B'>B
                    ans[ord[p]] = ge+gt;
                }
                k=m;
            }
            for(int p=i;p<j;p++){ int bi=(int)(lower_bound(bs.begin(),bs.end(),B[ord[p]])-bs.begin())+1; upd(bi,1); total++; }
            i=j;
        }
        for(int i=0;i<N;i++) printf("%d%c", ans[i], i+1==N?'\n':' ');
    }
    return 0;
}
