#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using pii = pair<int, int>;
using vi = vector<int>;
using vll = vector<long long>;
using vvl = vector<vll>;
using vvi = vector<vi>;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};

TreeNode* buildTree(vector<int>& arr, int i) {
    if (i >= arr.size() || arr[i] == -1) return NULL;
    TreeNode* root = new TreeNode(arr[i]);
    root->left = buildTree(arr, 2*i + 1);
    root->right = buildTree(arr, 2*i + 2);
    return root;
}

void postorderTraversal(TreeNode* root, vector<int> &postorder){
    stack<TreeNode*> st1, st2;
    if(root == nullptr) return;
    st1.push(root);
    while(!st1.empty()){
        root = st1.top();
        st1.pop();
        st2.push(root);
        if(root->left != nullptr) st1.push(root->left);
        if(root->right != nullptr) st1.push(root->right);
    }
    while(!st2.empty()){
        postorder.push_back(st2.top()->val);
        st2.pop();
    }
}

void solve() {
    vector<int> arr = {1, 2, 3, 4, 5, -1, 6};
    TreeNode* root = buildTree(arr, 0);
    vector<int> postorder;

    postorderTraversal(root, postorder);
    cout << "Postorder Traversal: ";
    for(auto it: postorder){
        cout << it << " ";
    } cout << endl;
}

signed main() {
#ifndef ONLINE_JUDGE
    freopen("../input.txt", "r", stdin);
    freopen("../output.txt", "w", stdout);
#endif

    int t = 1;
    // cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}