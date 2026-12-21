class Solution {
    // isMax = true  -> sum of maximums of all subarrays
    // isMax = false -> sum of minimums of all subarrays
    long long contribution(const vector<int>& nums, bool isMax) {
        int n = nums.size();
        long long res = 0;
        vector<int> st;
        for (int i = 0; i <= n; ++i) {
            while (!st.empty() &&
                   (i == n || (isMax ? nums[st.back()] <= nums[i]
                                     : nums[st.back()] >= nums[i]))) {
                int mid = st.back(); st.pop_back();
                int left = st.empty() ? -1 : st.back();
                res += (long long)nums[mid] * (mid - left) * (i - mid);
            }
            st.push_back(i);
        }
        return res;
    }

public:
    long long subArrayRanges(vector<int>& nums) {
        return contribution(nums, true) - contribution(nums, false);
    }
};