#include <bits/stdc++.h>
using namespace std;

struct Node {
    int val;
    Node *left;
    Node *right;
    Node(int v) : val(v), left(NULL), right(NULL) {}
};

Node *root = NULL;

void insertVal(int v) {
    Node *cur = root;
    if (cur == NULL) {
        root = new Node(v);
        return;
    }
    while (true) {
        if (v < cur->val) {
            if (cur->left == NULL) {
                cur->left = new Node(v);
                return;
            }
            cur = cur->left;
        } else {
            if (cur->right == NULL) {
                cur->right = new Node(v);
                return;
            }
            cur = cur->right;
        }
    }
}

void preorder(Node *t, vector<int> &out) {
    if (t == NULL) return;
    out.push_back(t->val);
    preorder(t->left, out);
    preorder(t->right, out);
}

void inorder(Node *t, vector<int> &out) {
    if (t == NULL) return;
    inorder(t->left, out);
    out.push_back(t->val);
    inorder(t->right, out);
}

void postorder(Node *t, vector<int> &out) {
    if (t == NULL) return;
    postorder(t->left, out);
    postorder(t->right, out);
    out.push_back(t->val);
}

void printSeq(const string &label, const vector<int> &v) {
    cout << label;
    for (size_t i = 0; i < v.size(); ++i) {
        if (i) cout << ' ';
        cout << v[i];
    }
    cout << '\n';
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    if (!(cin >> n)) return 0;
    for (int i = 0; i < n; ++i) {
        int x;
        if (!(cin >> x)) break;
        insertVal(x);
    }

    vector<int> pre, in, post;
    preorder(root, pre);
    inorder(root, in);
    postorder(root, post);

    printSeq("Pre order : ", pre);
    printSeq("In order  : ", in);
    printSeq("Post order: ", post);
    return 0;
}
