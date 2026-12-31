#include <cstdio>
#include <vector>
using namespace std;
int main(){
    int N,M; if(scanf("%d %d",&N,&M)!=2) return 0;
    int sz=1; while(sz<M) sz<<=1;
    vector<int> seg((size_t)2*sz,0);
    vector<int> track((size_t)N+1,0);
    vector<int> assign((size_t)N+1,0);
    for(int i=0;i<N;i++){
        int w; scanf("%d",&w);
        // find leftmost position with value < w  (leaves hold 0 initially)
        int node=1;
        while(node<sz){
            if(seg[(size_t)2*node]<w) node=2*node;
            else node=2*node+1;
        }
        int idx=node-sz;
        track[(size_t)w]=idx+1; assign[(size_t)i]=idx+1;
        // update leaf to w
        seg[(size_t)node]=w;
        node>>=1;
        while(node>=1){
            int a=seg[(size_t)2*node], b=seg[(size_t)2*node+1];
            seg[(size_t)node]= a<b?a:b;
            if(node==1) break;
            node>>=1;
        }
    }
    for(int k=0;k<N;k++) printf("%d%c",assign[(size_t)k], (k==N-1)?'\n':' ');
    for(int k=1;k<=N;k++) printf("%d%c",track[(size_t)k], (k==N)?'\n':' ');
    return 0;
}
