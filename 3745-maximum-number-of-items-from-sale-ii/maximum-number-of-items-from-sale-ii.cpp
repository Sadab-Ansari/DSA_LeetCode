class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();
        vector<long long> cnt(n + 1, 0), mult(n + 1, 0);
        for (auto& it : items) cnt[it[0]]++;
        for (int f = 1; f <= n; f++)
            for (int g = f; g <= n; g += f)
                mult[f] += cnt[g];

        long long m = LLONG_MAX;
        vector<pair<long long, long long>> doubles; // {price, count}
        for (auto& it : items) {
            m = min(m, (long long)it[1]);
            long long deg = mult[it[0]] - 1;
            if (deg > 0) doubles.push_back({it[1], deg});
        }
        sort(doubles.begin(), doubles.end());

        long long rem = budget, ans = 0;
        for (auto& [p, c] : doubles) {
            if (p > 2 * m || p > rem) break;
            long long take = min(c, rem / p);
            ans += 2 * take;
            rem -= take * p;
        }
        ans += rem / m;
        return (int)ans;
    }
};