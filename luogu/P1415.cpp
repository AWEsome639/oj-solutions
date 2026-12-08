#include <cstdio>
#include <cstring>
#include <vector>
#include <string>
using namespace std;
static char s[505];
int n;
int cmpSub(int a1,int b1,int a2,int b2){
    while(a1<=b1 && s[a1]=='0') a1++;
    while(a2<=b2 && s[a2]=='0') a2++;
    int l1=b1-a1+1, l2=b2-a2+1;
    if(l1!=l2) return l1<l2? -1:1;
    for(int k=0;k<l1;k++){ if(s[a1+k]!=s[a2+k]) return s[a1+k]<s[a2+k]? -1:1; }
    return 0;
}
int main(){
    if(scanf("%s",s)!=1)return 0;
    n=strlen(s);
    // 步骤 1：g[i] = 前缀 [0..i] 的「最小末数」那一块的起点
    vector<int> g(n,-1);
    for(int i=0;i<n;i++){
        for(int j=i;j>=0;j--){
            if(j==0){ g[i]=0; break; }
            if(g[j-1]<0) continue;
            if(cmpSub(j,i,g[j-1],j-1)>0){ g[i]=j; break; }
        }
    }
    int lastStart=g[n-1];
    // 步骤 2：从右往左，bf[i] = 后缀 [i..n-1] 能合法拆（末数恰为 L）时「首块」的最大值
    vector<int> bfEnd(n,-1);
    for(int i=n-1;i>=0;i--){
        for(int q=i;q<n;q++){
            bool ok;
            if(q==n-1) ok = (cmpSub(i,n-1,lastStart,n-1)==0);
            else ok = (bfEnd[q+1]>=0 && cmpSub(i,q,q+1,bfEnd[q+1])<0);
            if(ok){
                if(bfEnd[i]<0 || cmpSub(i,q,i,bfEnd[i])>0) bfEnd[i]=q;
            }
        }
    }
    // 步骤 3：从左往右贪心取尽可能大的块
    int p=0, ps=-1, pe=-1;
    vector<pair<int,int>> out;
    while(p<n){
        int bs=-1;
        for(int q=p;q<n;q++){
            if(ps>=0 && cmpSub(p,q,ps,pe)<=0) continue;
            bool ok;
            if(q==n-1) ok = (cmpSub(p,n-1,lastStart,n-1)==0);
            else ok = (bfEnd[q+1]>=0 && cmpSub(p,q,q+1,bfEnd[q+1])<0);
            if(ok && (bs<0 || cmpSub(p,q,p,bs)>0)) bs=q;
        }
        if(bs<0){ bs=n-1; }   // 理论上不会走到（整体一块总可行）
        out.push_back({p,bs});
        ps=p; pe=bs; p=bs+1;
    }
    for(size_t i=0;i<out.size();i++){
        for(int k=out[i].first;k<=out[i].second;k++) putchar(s[k]);
        if(i+1<out.size()) putchar(',');
    }
    putchar('\n');
    return 0;
}
