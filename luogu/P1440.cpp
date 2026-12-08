#include <cstdio>
#include <vector>
#include <deque>
using namespace std;
static inline int readInt(){
    int c=getchar_unlocked(); while(c<'0'||c>'9') c=getchar_unlocked();
    int x=0; while(c>='0'&&c<='9'){ x=x*10+(c-'0'); c=getchar_unlocked(); }
    return x;
}
static char obuf[1<<25];
int olen=0;
static inline void writeInt(long long x){
    if(x==0){ obuf[olen++]='0'; obuf[olen++]='\n'; return; }
    char t[24]; int k=0;
    while(x){ t[k++]=char('0'+x%10); x/=10; }
    while(k) obuf[olen++]=t[--k];
    obuf[olen++]='\n';
}
int main(){
    int n=readInt(), m=readInt();
    vector<int> a(n+1);
    for(int i=1;i<=n;i++) a[i]=readInt();
    deque<int> dq;
    for(int i=1;i<=n;i++){
        // 区间为 [i-m, i-1]
        while(!dq.empty() && dq.front() < i-m) dq.pop_front();
        if(i==1) writeInt(0);
        else writeInt(a[dq.front()]);
        while(!dq.empty() && a[dq.back()] >= a[i]) dq.pop_back();
        dq.push_back(i);
    }
    fwrite(obuf,1,olen,stdout);
    return 0;
}
