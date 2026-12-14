class Solution {
    int count(const vector<vector<int>>& g) {
        int m = g.size(), n = g[0].size(), res = 0;
        vector<int> below(n, 0), cur(n);
        for (int i = m - 1; i >= 0; --i) {
            for (int j = 0; j < n; ++j) {
                if (!g[i][j]) cur[j] = 0;
                else if (i == m - 1 || j == 0 || j == n - 1) cur[j] = 1;
                else cur[j] = 1 + min({below[j - 1], below[j], below[j + 1]});
                if (cur[j] > 1) res += cur[j] - 1;
            }
            swap(below, cur);
        }
        return res;
    }
public:
    int countPyramids(vector<vector<int>>& grid) {
        int total = count(grid);
        reverse(grid.begin(), grid.end());   // inverse pyramids = pyramids in flipped grid
        total += count(grid);
        reverse(grid.begin(), grid.end());   // restore input
        return total;
    }
};