#include <cstdio>
#include <vector>
#include <string>
using namespace std;
static vector<int> pow2(int k){
    vector<int> d; d.push_back(1);
    for(int t=0;t<k;t++){
        int carry=0;
        for(size_t i=0;i<d.size();i++){ int v=d[i]*2+carry; d[i]=v%10; carry=v/10; }
        if(carry) d.push_back(carry);
    }
    return d;
}
static string subBig(vector<int> a, vector<int> b){
    int borrow=0;
    for(size_t i=0;i<a.size();i++){
        int v=a[i]-(i<b.size()?b[i]:0)-borrow;
        if(v<0){ v+=10; borrow=1; } else borrow=0;
        a[i]=v;
    }
    int top=(int)a.size()-1;
    while(top>0 && a[top]==0) top--;
    string s;
    for(int i=top;i>=0;i--) s.push_back('0'+a[i]);
    return s;
}
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int N,M; scanf("%d %d",&N,&M);
        vector<int> hi=pow2(N+1), lo=pow2(M+1);
        printf("%s.00\n", subBig(hi,lo).c_str());
    }
    return 0;
}
