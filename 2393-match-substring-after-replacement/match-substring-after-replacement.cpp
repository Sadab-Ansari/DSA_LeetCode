class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        bool can[128][128] = {};
        for (int c = 0; c < 128; c++) can[c][c] = true;
        for (auto& m : mappings) can[m[0]][m[1]] = true;

        int n = s.size(), m = sub.size();
        for (int i = 0; i + m <= n; i++) {
            int j = 0;
            while (j < m && can[sub[j]][s[i + j]]) j++;
            if (j == m) return true;
        }
        return false;
    }
};