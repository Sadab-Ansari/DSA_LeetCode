class Solution {
    string a, b;
    int n, m;
    static const int OFF = 1000;
    vector<vector<vector<char>>> memo;

    bool dfs(int i, int j, int diff) {
        if (i == n && j == m) return diff == 0;
        char &res = memo[i][j][diff + OFF];
        if (res != -1) return res;

        bool ok = false;

        if (i < n && isdigit(a[i])) {
            // s1 contributes a number -> s1 gets ahead
            int val = 0;
            for (int k = i; k < n && isdigit(a[k]) && !ok; ++k) {
                val = val * 10 + (a[k] - '0');
                ok = dfs(k + 1, j, diff + val);
            }
        } else if (j < m && isdigit(b[j])) {
            // s2 contributes a number -> s2 gets ahead
            int val = 0;
            for (int k = j; k < m && isdigit(b[k]) && !ok; ++k) {
                val = val * 10 + (b[k] - '0');
                ok = dfs(i, k + 1, diff - val);
            }
        } else if (diff == 0) {
            // both at letters (or one exhausted): must match exactly
            if (i < n && j < m && a[i] == b[j])
                ok = dfs(i + 1, j + 1, 0);
        } else if (diff > 0) {
            // s1 has pending wildcards; consume a letter from s2
            if (j < m) ok = dfs(i, j + 1, diff - 1);
        } else {
            // s2 has pending wildcards; consume a letter from s1
            if (i < n) ok = dfs(i + 1, j, diff + 1);
        }

        return res = ok;
    }

public:
    bool possiblyEquals(string s1, string s2) {
        a = s1; b = s2;
        n = a.size(); m = b.size();
        memo.assign(n + 1, vector<vector<char>>(m + 1, vector<char>(2 * OFF + 1, -1)));
        return dfs(0, 0, 0);
    }
};