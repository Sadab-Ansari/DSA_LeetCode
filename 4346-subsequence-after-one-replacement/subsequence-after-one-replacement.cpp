class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size(), m = t.size();
        if (n > m) return false;

        // pre[i]: chars of t consumed to greedily match s[0..i-1]
        vector<int> pre(n + 1, m + 1);
        pre[0] = 0;
        for (int i = 0, j = 0; i < n; i++) {
            while (j < m && t[j] != s[i]) j++;
            if (j == m) break;          // rest stay m+1 (impossible)
            pre[i + 1] = ++j;
        }

        // suf[i]: latest start in t such that s[i..] matches t[suf[i]..]
        vector<int> suf(n + 1, -1);
        suf[n] = m;
        for (int i = n - 1, j = m - 1; i >= 0; i--) {
            while (j >= 0 && t[j] != s[i]) j--;
            if (j < 0) break;           // rest stay -1 (impossible)
            suf[i] = j--;
        }

        // Try replacing each index i
        for (int i = 0; i < n; i++) {
            if (pre[i] <= m && suf[i + 1] >= 0 && pre[i] < suf[i + 1])
                return true;
        }
        return false;
    }
};