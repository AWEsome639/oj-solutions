#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;
    vector<long long> A(N);
    for (int i = 0; i < N; i++) cin >> A[i];
    vector<long long> B(M);
    for (int i = 0; i < M; i++) cin >> B[i];

    // Sort boxes by price ascending
    sort(A.begin(), A.end());

    // Sort people by requirement ascending
    sort(B.begin(), B.end());

    // Greedy: process people from largest requirement to smallest.
    // For each person, pick the cheapest box that satisfies them
    // among the remaining boxes. Use a multiset of available boxes.
    // Actually, better: sort both ascending, use a pointer over boxes
    // and a multiset of candidate boxes.

    // Approach: iterate people in ascending order of B.
    // Maintain a multiset of boxes whose A >= current B (candidates).
    // For each person, pick the smallest candidate (cheapest price).
    multiset<long long> candidates;
    int ptr = 0;
    long long total = 0;
    bool possible = true;

    for (int i = 0; i < M; i++) {
        // Add all boxes with A >= B[i] that haven't been added yet
        while (ptr < N && A[ptr] < B[i]) {
            ptr++;
        }
        // Now add boxes from ptr to N-1 that are >= B[i]
        // But we need to add them incrementally. Actually, since B is sorted
        // ascending, we can add boxes as we go: add all boxes with A >= B[i]
        // that haven't been added. But boxes with A < B[i] are useless for
        // this and future people (since B is ascending). So we skip them.
        // However, we need to add boxes that are >= B[i] but we haven't added
        // yet. Since B is ascending, the set of boxes >= B[i] grows as i grows.
        // So we can add boxes from ptr to N-1 incrementally.
        // Actually, let's add all boxes with A >= B[i] that we haven't added.
        // We can do: while ptr < N and A[ptr] < B[i], ptr++. Then add boxes
        // from ptr to N-1? No, that would add too many.
        // Better: add boxes one by one as we advance ptr.
        // Let's restructure: we add boxes to candidates as we go.
        // We want to add all boxes with A >= B[i]. Since B is ascending,
        // the threshold increases. So we can add boxes in order of A.
        // Let's sort A ascending. We'll add boxes to candidates when A[ptr] >= B[i].
        // But we need to add all boxes that are >= B[i], not just one.
        // Actually, we can add boxes incrementally: for each person, we add
        // all boxes with A >= B[i] that haven't been added yet. Since B is
        // ascending, the set of boxes >= B[i] is a superset of those >= B[i-1].
        // So we can add boxes from some index to N-1.
        // Let's use a different approach: add all boxes to a multiset initially,
        // then for each person, find the smallest box >= B[i] and remove it.
        // But that's O(N log N) per person, too slow.
        // Better: sort A ascending. For each person in ascending B order,
        // we want the cheapest box >= B[i]. We can use a multiset of boxes
        // that are >= B[i] and haven't been used. We add boxes to the multiset
        // as we go: when we move to the next person, we add boxes that are
        // >= B[i] but < B[i+1]? No.
        // Actually, we can add all boxes to a multiset initially, then for each
        // person, find the smallest box >= B[i] using lower_bound. But that's
        // O(M log N) which is acceptable (2e5 * log(2e5)).
        // Let's do that.
    }

    // Let's restart with a cleaner approach.
    // Sort A ascending. Sort B ascending.
    // Use a multiset of all A values.
    // For each person i from 0 to M-1:
    //   Find the smallest box in the multiset that is >= B[i].
    //   If none, impossible.
    //   Otherwise, add its price to total and remove it from the multiset.
    // This is O(M log N) which is acceptable.

    multiset<long long> boxes(A.begin(), A.end());
    total = 0;
    possible = true;

    for (int i = 0; i < M; i++) {
        auto it = boxes.lower_bound(B[i]);
        if (it == boxes.end()) {
            possible = false;
            break;
        }
        total += *it;
        boxes.erase(it);
    }

    if (possible) {
        cout << total << "\n";
    } else {
        cout << -1 << "\n";
    }

    return 0;
}
