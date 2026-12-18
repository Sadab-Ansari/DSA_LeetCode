class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();
        vector<long long> pn(n + 1, 0), pc(n + 1, 0);
        for (int i = 0; i < n; i++) {
            pn[i + 1] = pn[i] + nums[i];
            pc[i + 1] = pc[i] + cost[i];
        }

        vector<long long> dp(n + 1, LLONG_MAX);
        dp[0] = 0;
        for (int r = 1; r <= n; r++) {
            for (int l = 0; l < r; l++) {
                long long val = dp[l]
                              + pn[r] * (pc[r] - pc[l])
                              + (long long)k * (pc[n] - pc[l]);
                dp[r] = min(dp[r], val);
            }
        }
        return dp[n];
    }
};