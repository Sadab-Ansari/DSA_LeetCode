class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        vector<int> diff(n + 1, 0);

        for (int i = 0; i < n; i++) {
            if (lights[i] > 0) {
                int l = max(0, i - lights[i]);
                int r = (lights[i] >= n - 1 - i) ? n - 1 : i + lights[i];
                diff[l]++;
                diff[r + 1]--;
            }
        }

        // Turn diff into coverage counts
        for (int i = 1; i < n; i++) diff[i] += diff[i - 1];

        int ans = 0;
        int i = 0;
        while (i < n) {
            if (diff[i] > 0) {
                i++;        // already visible
            } else {
                ans++;      // bulb at i + 1 covers i, i+1, i+2
                i += 3;
            }
        }
        return ans;
    }
};