#include <cstdio>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;
int main(){
    int n; 
    if(scanf("%d",&n)!=1) return 0;
    char buf[1600005];
    scanf("%s", buf);
    string s = buf;
    vector<int> val(s.size()), c0(s.size()), c1(s.size());
    for(size_t i=0;i<s.size();i++){
        val[i] = s[i]-'0';
        c0[i] = (val[i]==0)?0:1;
        c1[i] = (val[i]==1)?0:1;
    }
    while(val.size()>1){
        size_t m = val.size()/3;
        vector<int> nv(m), n0(m), n1(m);
        for(size_t i=0;i<m;i++){
            int a=val[3*i], b=val[3*i+1], c=val[3*i+2];
            nv[i] = (a+b+c>=2)?1:0;
            int x[3]={c0[3*i],c0[3*i+1],c0[3*i+2]};
            sort(x,x+3);
            n0[i]=x[0]+x[1];
            int y[3]={c1[3*i],c1[3*i+1],c1[3*i+2]};
            sort(y,y+3);
            n1[i]=y[0]+y[1];
        }
        val.swap(nv); c0.swap(n0); c1.swap(n1);
    }
    int ans = val[0]==0 ? c1[0] : c0[0];
    printf("%d\n", ans);
    return 0;
}
