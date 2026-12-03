class Solution {
    vector<int> topoSort(vector<vector<int>>& adj, vector<int>& indeg, int n) {
        queue<int> q;
        for (int i = 0; i < n; i++)
            if (indeg[i] == 0) q.push(i);

        vector<int> order;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            order.push_back(u);
            for (int v : adj[u])
                if (--indeg[v] == 0) q.push(v);
        }
        return order.size() == n ? order : vector<int>{};   // empty => cycle
    }

public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        // 1. Give ungrouped items their own unique group
        for (int i = 0; i < n; i++)
            if (group[i] == -1) group[i] = m++;

        // 2. Build item graph and group graph
        vector<vector<int>> itemAdj(n), groupAdj(m);
        vector<int> itemIndeg(n, 0), groupIndeg(m, 0);

        for (int i = 0; i < n; i++) {
            for (int b : beforeItems[i]) {
                itemAdj[b].push_back(i);
                itemIndeg[i]++;
                if (group[b] != group[i]) {
                    groupAdj[group[b]].push_back(group[i]);
                    groupIndeg[group[i]]++;
                }
            }
        }

        // 3. Topologically sort both
        vector<int> itemOrder = topoSort(itemAdj, itemIndeg, n);
        vector<int> groupOrder = topoSort(groupAdj, groupIndeg, m);
        if (itemOrder.empty() || groupOrder.empty()) return {};

        // 4. Bucket items by group, keeping item topological order inside each
        vector<vector<int>> buckets(m);
        for (int item : itemOrder)
            buckets[group[item]].push_back(item);

        vector<int> result;
        for (int g : groupOrder)
            for (int item : buckets[g])
                result.push_back(item);
        return result;
    }
};