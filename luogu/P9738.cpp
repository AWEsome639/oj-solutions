#include <cstdio>
#include <vector>
#include <string>
using namespace std;
int n,m;
vector<string> A,B;
// 在 W（有序）中从指针 ptr 起找「> last 且首字母 ∈ {c, c+1}」的最小词，返回下标或 -1
int findNext(const vector<string>& W,int& ptr,const string& last,char c){
    int sz=W.size();
    // 先跳过 <= last 的（ptr 单调）
    while(ptr<sz && !(W[ptr]>last)) ptr++;
    for(int i=ptr;i<sz;i++){
        char f=W[i][0];
        if(f==c || f==(char)(c+1)){
            // 还需保证 > last（前面已保证 ptr 之前跳过，i>=ptr）
            if(W[i]>last){ return i; }
        }
        if(f>(char)(c+1)) return -1;   // 后面的首字母更大，不可能合法
    }
    return -1;
}
int main(){
    if(scanf("%d %d",&n,&m)!=2)return 0;
    A.resize(n); B.resize(m);
    char buf[200005];
    for(int i=0;i<n;i++){ if(scanf("%s",buf[0]?buf:buf)!=1) return 0; A[i]=buf; }
    for(int i=0;i<m;i++){ if(scanf("%s",buf)!=1) return 0; B[i]=buf; }
    if(n==0){ printf("Zoe\n"); return 0; }
    // Leona 先说他字典序最小的词
    string last=A[0];
    char c=last[0];
    int ptrA=1, ptrB=0;
    bool leonaTurn=false;   // 接下来轮到 Zoe
    int moves=1;
    while(true){
        if(!leonaTurn){
            int idx=findNext(B,ptrB,last,c);
            if(idx<0){ printf("Leona\n"); return 0; }
            last=B[idx]; c=last[0]; ptrB=idx+1; leonaTurn=true;
        } else {
            int idx=findNext(A,ptrA,last,c);
            if(idx<0){ printf("Zoe\n"); return 0; }
            last=A[idx]; c=last[0]; ptrA=idx+1; leonaTurn=false;
        }
        moves++;
        if(moves>n+m+5) break;
    }
    printf("Leona\n");
    return 0;
}
