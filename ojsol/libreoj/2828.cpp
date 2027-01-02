#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int N, P;
    scanf("%d %d", &N, &P);
    vector<pair<int, int>> rest;
    long long fuel = 0;
    int pick = 1;

    for (int i = 1; i <= N; ++i) {
        int A, B;
        scanf("%d %d", &A, &B);

        if (i == P)
            fuel = A;
        else
            rest.push_back(make_pair(B, A));
    }

    sort(rest.begin(), rest.end());

    for (size_t i = 0; i < rest.size(); ++i) {
        int B = rest[i].first, A = rest[i].second;

        if (fuel >= B && A >= B) {
            fuel += A - B;
            ++pick;
        }
    }

    printf("%lld\n%d\n", fuel, pick);
    return 0;
}
