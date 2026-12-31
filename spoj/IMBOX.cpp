#include <cstdio>
#include <algorithm>
#include <vector>
using namespace std;
struct Box{int x1,y1,x2,y2;};
static bool cmp(const Box&a,const Box&b){ if(a.x1!=b.x1) return a.x1<b.x1; return a.x2>b.x2; }
static Box bs[100005];
static int st[100005];
int main(){
    int n; if(scanf("%d",&n)!=1) return 0;
    for(int i=0;i<n;i++){
        int x1,y1,x2,y2; scanf("%d %d %d %d",&x1,&y1,&x2,&y2);
        if(x1>x2) swap(x1,x2);
        if(y1>y2) swap(y1,y2);
        bs[i].x1=x1; bs[i].y1=y1; bs[i].x2=x2; bs[i].y2=y2;
    }
    sort(bs,bs+n,cmp);
    long long tot=0;
    int top=0; /* st[0] outermost */
    for(int i=0;i<n;i++){
        while(top>0 && bs[st[top-1]].x2<bs[i].x1) top--;
        bool inside=false;
        if(top>0){
            const Box&outer=bs[st[0]];
            if(outer.y1<bs[i].y1 && outer.y2>bs[i].y2) inside=true;
        }
        if(!inside) tot+=(long long)(bs[i].x2-bs[i].x1)*(long long)(bs[i].y2-bs[i].y1);
        st[top++]=i;
    }
    printf("%lld\n",tot);
    return 0;
}
