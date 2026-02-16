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

void inorderTraversal(TreeNode* root, vector<int> &inorder){
    if(root == NULL) return;
    inorderTraversal(root->left, inorder);
    inorder.push_back(root->val);
    inorderTraversal(root->right, inorder);
}

void inorderIterative(TreeNode* root, vector<int> &inorder){
    if(root == nullptr) return;
    stack<TreeNode*> st;
    TreeNode* node = root;
    while(true){ 
        if(node != nullptr) {
            st.push(node);
            node = node->left;
        } else {
            if(st.empty()) break;
            node = st.top();
            st.pop();
            inorder.push_back(node->val);
            node = node->right;
        }
    }
}

void solve() {
    vector<int> arr = {1, 2, 3, 4, 5, -1, 6};
    TreeNode* root = buildTree(arr, 0);
    
    vector<int> inorder;
    inorderTraversal(root, inorder);
    cout << "Inorder Traversal: ";
    for(auto it: inorder){
        cout << it << " ";
    } cout << endl;
    vector<int> inorder2;
    inorderIterative(root, inorder2);
    cout << "Inorder Traversal Iterative: ";
    for(auto it: inorder2){
        cout << it << " ";
    }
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