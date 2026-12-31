#include <cstdio>
#include <vector>
#include <algorithm>
int main(){
    std::vector<long long> v;
    long long x;
    while (scanf("%lld", &x) == 1) v.push_back(x);
    std::sort(v.begin(), v.end());
    size_t i = 0;
    while (i < v.size()) {
        size_t j = i;
        while (j + 1 < v.size() && v[j+1] == v[j] + 1) j++;
        printf("for (int i = %lld; i <= %lld; i++) cout << i << \" \";\n", v[i], v[j]);
        i = j + 1;
    }
    return 0;
}
