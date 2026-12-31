#include <cstdio>
#include <vector>
#include <string>
using namespace std;
int main(){
    int n; scanf("%d",&n);
    vector<int> p(n+1);
    for(int i=1;i<=n;i++) scanf("%d",&p[i]);
    vector<string> ops;
    char bb[24];
    int guard=0;
    while(true){
        int a=-1;
        for(int i=1;i<=n;i+=2) if(p[i]%2==0){ a=i; break; }
        if(a<0) break;
        if(a==n){ swap(p[n-2],p[n]); snprintf(bb,sizeof(bb),"B %d",n-2); ops.push_back(bb); if(++guard>200000)break; continue; }
        int b=-1;
        for(int j=2;j<=n;j+=2) if(p[j]%2==1){ b=j; break; }
        if(b<0) break;
        while(b!=a+1){
            int i;
            if(b>a+1){ i=b-2; } else { i=b; }
            swap(p[i],p[i+2]);
            snprintf(bb,sizeof(bb),"B %d",i); ops.push_back(bb);
            b += (b>a+1)? -2 : 2;
            if(++guard>200000) break;
        }
        swap(p[a],p[a+1]);
        snprintf(bb,sizeof(bb),"A %d",a); ops.push_back(bb);
        if(++guard>200000) break;
    }
    for(int off=0;off<2;off++){
        bool moved=true;
        while(moved){
            moved=false;
            for(int i=1+off;i+2<=n;i+=2){
                if(p[i]>p[i+2]){
                    swap(p[i],p[i+2]);
                    snprintf(bb,sizeof(bb),"B %d",i); ops.push_back(bb);
                    moved=true;
                }
            }
        }
    }
    printf("%d\n",(int)ops.size());
    for(size_t i=0;i<ops.size();i++) printf("%s\n",ops[i].c_str());
    return 0;
}
