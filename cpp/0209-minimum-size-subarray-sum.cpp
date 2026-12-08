/*
    Given an array of positive integers nums and a positive integer target,
    return the minimal length of a contiguous subarray [numsl, numsl+1, ..., numsr-1, numsr]
    of which the sum is greater than or equal to target.
    If there is no such subarray, return 0 instead.
    Ex. target = 7, nums = [2,3,1,2,4,3] -> 2
        target = 4, nums = [1,4,4] -> 1

    Sliding window: expand right pointer, shrink left pointer while sum >= target.

    Time: O(n)
    Space: O(1)
*/

class Solution {
public:
    int minSubArrayLen(int target, vector<int>& nums) {
        int l = 0;
        int total = 0;
        int res = INT_MAX;

        for (int r = 0; r < (int)nums.size(); r++) {
            total += nums[r];
            while (total >= target) {
                res = min(res, r - l + 1);
                total -= nums[l];
                l++;
            }
        }

        return res == INT_MAX ? 0 : res;
    }
};
