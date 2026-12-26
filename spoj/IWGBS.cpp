#include <bits/stdc++.h>
using namespace std;
vector<int> addv(const vector<int>&a,const vector<int>&b){
    vector<int> r; int n=max(a.size(),b.size()), carry=0;
    for(int i=0;i<n||carry;i++){
        int s=carry+(i<(int)a.size()?a[i]:0)+(i<(int)b.size()?b[i]:0);
        r.push_back(s%1000000000); carry=s/1000000000;
    }
    return r;
}
int main(){
    int N;
    if(scanf("%d",&N)!=1) return 0;
    vector<int> a(1,1), b(1,1); // F1,F2
    for(int k=3;k<=N+2;k++){ vector<int> c=addv(a,b); a=b; b=c; }
    printf("%d", b.back());
    for(int i=(int)b.size()-2;i>=0;i--) printf("%09d", b[i]);
    printf("\n");
    return 0;
}
