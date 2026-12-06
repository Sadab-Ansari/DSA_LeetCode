class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> balance;   // out-degree minus in-degree
        adj.reserve(pairs.size() * 2);
        balance.reserve(pairs.size() * 2);

        for (auto& p : pairs) {
            adj[p[0]].push_back(p[1]);
            balance[p[0]]++;
            balance[p[1]]--;
        }

        // Start where out - in == 1; otherwise it's a cycle, start anywhere
        int start = pairs[0][0];
        for (auto& [node, b] : balance) {
            if (b == 1) { start = node; break; }
        }

        // Iterative Hierholzer
        vector<int> path;
        stack<int> st;
        st.push(start);
        while (!st.empty()) {
            int u = st.top();
            auto& edges = adj[u];
            if (!edges.empty()) {
                int v = edges.back();
                edges.pop_back();
                st.push(v);
            } else {
                path.push_back(u);
                st.pop();
            }
        }

        reverse(path.begin(), path.end());

        vector<vector<int>> result;
        result.reserve(pairs.size());
        for (int i = 0; i + 1 < (int)path.size(); i++) {
            result.push_back({path[i], path[i + 1]});
        }
        return result;
    }
};