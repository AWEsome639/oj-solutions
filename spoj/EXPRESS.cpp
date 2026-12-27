#include <bits/stdc++.h>
using namespace std;

// Node structure for expression tree
struct Node {
    char val;
    Node *left, *right;
    Node(char v) : val(v), left(nullptr), right(nullptr) {}
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    string s;
    while (T--) {
        cin >> s;
        stack<Node*> st;
        for (char c : s) {
            if (islower(c)) {
                st.push(new Node(c));
            } else { // operator
                Node *a = st.top(); st.pop();
                Node *b = st.top(); st.pop();
                Node *op = new Node(c);
                op->left = b;
                op->right = a;
                st.push(op);
            }
        }
        Node *root = st.top();

        // Standard BFS (level order, left to right), then reverse the whole sequence
        vector<char> res;
        queue<Node*> q;
        q.push(root);
        while (!q.empty()) {
            Node *cur = q.front(); q.pop();
            res.push_back(cur->val);
            if (cur->left) q.push(cur->left);
            if (cur->right) q.push(cur->right);
        }
        reverse(res.begin(), res.end());
        for (char c : res) cout << c;
        cout << '\n';

        // Free memory
        // Post-order delete
        stack<Node*> del;
        del.push(root);
        while (!del.empty()) {
            Node *cur = del.top(); del.pop();
            if (cur->left) del.push(cur->left);
            if (cur->right) del.push(cur->right);
            delete cur;
        }
    }
    return 0;
}
