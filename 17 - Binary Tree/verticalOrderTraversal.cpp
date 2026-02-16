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
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

TreeNode* buildTree(const vector<int>& arr) {
    if (arr.empty()) return nullptr;
    vector<TreeNode*> nodes(arr.size(), nullptr);
    for (int i = 0; i < arr.size(); i++) {
        if (arr[i] != -1) nodes[i] = new TreeNode(arr[i]);
    }
    for (int i = 0; i < arr.size(); i++) {
        if (nodes[i]) {
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            if (left < arr.size()) nodes[i]->left = nodes[left];
            if (right < arr.size()) nodes[i]->right = nodes[right];
        }
    }
    return nodes[0];
}

vvi verticalOrderTraversal(TreeNode* root){
    // we kept vertical first to sort it according to vertical, then level wise
    map<int, map<int, multiset<int>>> nodes; // {vertical, {level, nodes} }
    queue<pair<TreeNode*, pair<int, int>>> q; // {node, {level, vertical} }
    q.push({root, {0, 0}});
    while(!q.empty()){
        auto it = q.front();
        q.pop();
        TreeNode* node = it.first;
        int level = it.second.first;
        int vertical = it.second.second;
        nodes[vertical][level].insert(node->val);
        if(node->left){
            q.push({node->left, {level+1, vertical-1}});
        }
        if(node->right){
            q.push({node->right, {level+1, vertical+1}});
        }
    }
    vector<vector<int>> ans;
    for(auto p: nodes){
        vector<int> vert;
        for(auto q: p.second){
            vert.insert(vert.end(), q.second.begin(), q.second.end());
        }
        ans.push_back(vert);
    }
    return ans;
}

void solve() {
    // Example usage:
    vector<int> arr = {1, 2, 3, -1, 5};
    TreeNode* root = buildTree(arr);
    vvi ans;
    ans = verticalOrderTraversal(root);

    for(auto it: ans){
        for(auto i: it){
            cout << i << " ";
        } cout << endl;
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