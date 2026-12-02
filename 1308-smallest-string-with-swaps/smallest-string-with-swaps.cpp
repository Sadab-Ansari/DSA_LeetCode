class Solution {
    vector<int> parent, rnk;

    int find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];   // path compression
            x = parent[x];
        }
        return x;
    }

    void unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return;
        if (rnk[a] < rnk[b]) swap(a, b);
        parent[b] = a;
        if (rnk[a] == rnk[b]) rnk[a]++;
    }

public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        parent.resize(n);
        rnk.assign(n, 0);
        iota(parent.begin(), parent.end(), 0);

        for (auto& p : pairs) unite(p[0], p[1]);

        // Collect the characters of each component
        unordered_map<int, string> groups;
        for (int i = 0; i < n; i++) groups[find(i)] += s[i];

        // Sort each group descending so we can pop the smallest from the back
        for (auto& [root, chars] : groups)
            sort(chars.rbegin(), chars.rend());

        // Indices are visited in increasing order, so each position
        // gets the next smallest character of its group
        for (int i = 0; i < n; i++) {
            string& chars = groups[find(i)];
            s[i] = chars.back();
            chars.pop_back();
        }
        return s;
    }
};