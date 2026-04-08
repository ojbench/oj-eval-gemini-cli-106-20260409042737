#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MAXN = 100005;
vector<int> adj[MAXN];
int sz[MAXN];
int max_subtree[MAXN];
int parent_node[MAXN];
int order[MAXN];
int n, k;
vector<int> ans;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    if (!(cin >> n >> k)) return 0;
    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    
    // BFS to get order and parents
    int head = 0, tail = 0;
    order[tail++] = 1;
    parent_node[1] = 0;
    
    while (head < tail) {
        int u = order[head++];
        for (int v : adj[u]) {
            if (v != parent_node[u]) {
                parent_node[v] = u;
                order[tail++] = v;
            }
        }
    }
    
    // Process in reverse BFS order
    for (int i = 1; i <= n; ++i) {
        sz[i] = 1;
        max_subtree[i] = 0;
    }
    
    for (int i = n - 1; i >= 0; --i) {
        int u = order[i];
        int p = parent_node[u];
        if (p != 0) {
            sz[p] += sz[u];
            max_subtree[p] = max(max_subtree[p], sz[u]);
        }
    }
    
    for (int i = 1; i <= n; ++i) {
        int rest = n - sz[i];
        max_subtree[i] = max(max_subtree[i], rest);
        if (max_subtree[i] <= k) {
            ans.push_back(i);
        }
    }
    
    if (ans.empty()) {
        cout << "None\n";
    } else {
        sort(ans.rbegin(), ans.rend());
        for (int i = 0; i < ans.size(); ++i) {
            cout << ans[i] << (i + 1 == ans.size() ? "" : " ");
        }
        cout << "\n";
    }
    return 0;
}