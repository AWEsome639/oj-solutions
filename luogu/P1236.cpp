#include <cstdio>
#include <vector>
#include <string>
using namespace std;
struct Step{ long long a,b,r; char op; };
vector<Step> path;
bool dfs(vector<long long> v){
    if(v.size()==1) return v[0]==24;
    int n=v.size();
    for(int i=0;i<n;i++)for(int j=0;j<n;j++){
        if(i==j)continue;
        long long a=v[i], b=v[j];
        // 六种运算（a 与 b 有序）
        long long results[6]; char ops[6]; int cnt=0;
        results[cnt]=a+b; ops[cnt]='+'; cnt++;
        results[cnt]=a-b; ops[cnt]='-'; cnt++;
        results[cnt]=a*b; ops[cnt]='*'; cnt++;
        if(b!=0 && a%b==0){ results[cnt]=a/b; ops[cnt]='/'; cnt++; }
        // 注意：i>j 才枚举「反向」，避免重复
        if(i<j){
            results[cnt]=b-a; ops[cnt]='-'; cnt++;
            if(a!=0 && b%a==0){ results[cnt]=b/a; ops[cnt]='/'; cnt++; }
        }
        for(int k=0;k<cnt;k++){
            if(results[k]<=0) continue;                 // 中间结果须为正整数
            if(ops[k]=='-' && results[k]<=0) continue;
            // 构造新状态
            vector<long long> nv;
            for(int t=0;t<n;t++) if(t!=i && t!=j) nv.push_back(v[t]);
            nv.push_back(results[k]);
            path.push_back({a,b,results[k],ops[k]});
            if(dfs(nv)) return true;
            path.pop_back();
        }
    }
    return false;
}
int main(){
    vector<long long> a(4);
    for(int i=0;i<4;i++){ if(scanf("%lld",&a[i])!=1) return 0; }
    if(dfs(a)){
        for(auto&s:path) printf("%lld%c%lld=%lld\n", s.a, s.op, s.b, s.r);
    } else printf("No answer!\n");
    return 0;
}
