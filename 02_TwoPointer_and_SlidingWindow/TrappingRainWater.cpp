/*
============================================================
Problem Name : Trapping Rain Water
LeetCode ID  : 42
NeetCode ID  : trapping-rain-water
Difficulty   : Hard
Topic        : Two Pointers
Date Solved  : 2026-12-12

Problem Statement:
Given n non-negative integers representing an elevation map where the 
width of each bar is 1, compute how much water it can trap after raining.

Approach:
Two-Pointer Inward Convergence with Dynamic Prefix/Suffix Maxima:
- Water trapped at any index `i` is bounded by `min(max_left, max_right) - height[i]`.
- Maintain two pointers at opposite ends (`left = 0`, `right = n - 1`) and 
  track running boundary maxima `leftMax` and `rightMax`.
- While `left <= right`:
  - Compare `leftMax` and `rightMax`:
    - If `leftMax <= rightMax`:
      - The left boundary is guaranteed to be the limiting factor for `height[left]` 
        because `rightMax` is already at least as tall as `leftMax`.
      - Update `leftMax = max(leftMax, height[left])`.
      - Accumulate trapped water: `water += leftMax - height[left]`.
      - Advance `left++`.
    - Else (`rightMax < leftMax`):
      - The right boundary is the limiting factor for `height[right]`.
      - Update `rightMax = max(rightMax, height[right])`.
      - Accumulate trapped water: `water += rightMax - height[right]`.
      - Decrement `right--`.
- Return `water`.

Time Complexity  : O(N) single-pass traversal of height
Space Complexity : O(1) auxiliary space
============================================================
*/

class Solution {
public:
    int trap(vector<int>& height) {
        int n = height.size();
        if (n == 0) return 0;

        int left = 0;
        int right = n - 1;

        int leftMax = height[left];
        int rightMax = height[right];

        int water = 0;

        while (left <= right) {
            if (leftMax <= rightMax) {
                leftMax = max(leftMax, height[left]);
                water += leftMax - height[left];
                left++;
            } else {
                rightMax = max(rightMax, height[right]);
                water += rightMax - height[right];
                right--;
            }
        }

        return water;
    }
};