#include <cstdio>
#include <algorithm>
#include <vector>
using namespace std;
static char ibuf[1<<22];
static int ilen=0, ipos=0;
static inline int rd(){
    while(ipos<ilen && (ibuf[ipos]<'0'||ibuf[ipos]>'9') && ibuf[ipos]!='-') ipos++;
    if(ipos>=ilen) return -1;
    int s=1; if(ibuf[ipos]=='-'){s=-1;ipos++;}
    int v=0;
    while(ipos<ilen && ibuf[ipos]>='0' && ibuf[ipos]<='9'){ v=v*10+(ibuf[ipos]-'0'); ipos++; }
    return v*s;
}
int bit[100010];
inline void upd(int i){ for(;i<=100005;i+=i&-i) bit[i]++; }
inline int qry(int i){ int s=0; for(;i>0;i-=i&-i) s+=bit[i]; return s; }
int main(){
    ilen=(int)fread(ibuf,1,sizeof(ibuf),stdin);
    int n=rd();
    if(n<=0) return 0;
    vector<int> A(n), H(n);
    for(int i=0;i<n;i++){ A[i]=rd(); H[i]=rd(); }
    vector<int> idx(n);
    for(int i=0;i<n;i++) idx[i]=i;
    sort(idx.begin(), idx.end(), [&](int x,int y){
        if(A[x]!=A[y]) return A[x]<A[y];
        return H[x]<H[y];
    });
    vector<int> ans(n);
    int i=0;
    while(i<n){
        int j=i;
        while(j<n && A[idx[j]]==A[idx[i]]) j++;
        int lo=i, hi=j-1;
        for(int k=lo;k<=hi;k++) upd(H[idx[k]]+1);
        // count equal (A,H) runs inside group
        int p=lo;
        while(p<=hi){
            int q=p;
            while(q+1<=hi && H[idx[q+1]]==H[idx[p]]) q++;
            int runLen=q-p+1;
            for(int k=p;k<=q;k++) ans[idx[k]] = qry(H[idx[k]]+1) - runLen;
            p=q+1;
        }
        i=j;
    }
    char *outbuf=(char*)malloc(1<<24);
    int op=0;
    for(int k=0;k<n;k++){
        int v=ans[k];
        char tmp[16]; int tl=0;
        if(v==0) tmp[tl++]='0';
        while(v>0){ tmp[tl++]='0'+v%10; v/=10; }
        for(int t=tl-1;t>=0;t--) outbuf[op++]=tmp[t];
        outbuf[op++]='\n';
    }
    fwrite(outbuf,1,op,stdout);
    return 0;
}
