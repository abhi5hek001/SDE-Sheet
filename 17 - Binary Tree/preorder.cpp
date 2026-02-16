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

void preorderTraversal(TreeNode* root, vector<int>&preorder){
    stack<TreeNode*> st;
    if(root == nullptr) return;
    st.push(root);
    while(!st.empty()){
        root = st.top();
        st.pop();
        preorder.push_back(root->val);
        if(root->right != nullptr) st.push(root->right);
        if(root->left != nullptr) st.push(root->left);
    }
}

void solve() {
    vector<int> arr = {1,2,3,4,5,-1,8,-1,-1,6,7,9};
    TreeNode* root = buildTree(arr, 0);

    vector<int> preorder;
    preorderTraversal(root, preorder);
    cout << "Preorder Traversal: ";
    for(auto it: preorder){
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