class Solution {
public:
  vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
    int n = (int) pairs.size();
    unordered_map<int, vector<int>> adj;
    unordered_map<int, int> indegree, outdegree;
    for (auto &e : pairs) {
      int u = e[0];
      int v = e[1];
      adj[u].push_back(v);
      indegree[v]++;
      outdegree[u]++;
    }
    int starting_node = pairs[0][0];
    for (auto& [node, edges] : adj) {
      if (outdegree[node] - indegree[node] == 1) {
        starting_node = node;
        break;
      }
    }
    vector<int> eular_path;
    stack<int> st;
    st.push(starting_node);
    while (!st.empty()) {
      int u = st.top();
      if (!adj[u].empty()) {
        int v = adj[u].back();
        adj[u].pop_back();
        st.push(v);
      } else {
        eular_path.push_back(u);
        st.pop();
      }
    }
    reverse(eular_path.begin(), eular_path.end());
    vector<vector<int>> ans;
    for (int i = 0; i < (int) eular_path.size() - 1; i++) {
      ans.push_back({eular_path[i], eular_path[i + 1]});
    }
    return ans;
  }
};
