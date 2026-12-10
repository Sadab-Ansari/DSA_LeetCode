class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        unordered_map<int, int> pos;          // value -> index in nums
        for (int i = 0; i < nums.size(); i++)
            pos[nums[i]] = i;

        for (auto& op : operations) {
            int idx = pos[op[0]];             // where the old value is
            nums[idx] = op[1];                // replace it
            pos.erase(op[0]);
            pos[op[1]] = idx;                 // new value now lives there
        }
        return nums;
    }
};