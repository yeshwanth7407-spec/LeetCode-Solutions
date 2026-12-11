/*
============================================================
Problem Name : N-Queens
LeetCode ID  : 51
NeetCode ID  : n-queens
Difficulty   : Hard
Topic        : Backtracking
Date Solved  : 2026-12-11

Problem Statement:
The n-queens puzzle is the problem of placing n queens on an n x n 
chessboard such that no two queens attack each other. Given an integer n, 
return all distinct solutions to the n-queens puzzle. You may return 
the answer in any order. Each solution contains a distinct board 
configuration of the n-queens' placement, where 'Q' and '.' both 
indicate a queen and an empty space, respectively.

Approach:
Row-by-Row Backtracking with 1D Column Placement Array:
- Represent the board state compactly using a 1D integer array `p` of size `n` 
  initialized to `-1`, where `p[i] = c` denotes a queen placed at row `i`, column `c`.
- Since every row must contain exactly one queen, recurse row by row (`r` from `0` to `n - 1`):
  - Base Case (`r == n`):
    - Construct an `n x n` string board initialized with `'.'`, place `'Q'` at 
      `board[i][p[i]]` for each row `i`, and append to `ans`.
  - Recursive Step:
    - Iterate across all candidate columns `c` from `0` to `n - 1`.
    - Validate placement via `issafe(p, c, r)` against all previously placed rows `i < r`:
      - Same column check: `p[i] == c`.
      - Diagonal conflict check: `abs(r - i) == abs(c - p[i])`.
    - If safe, assign `p[r] = c`, recurse to `r + 1`, and backtrack by resetting `p[r] = -1`.

Time Complexity  : O(N!) upper bound for exploring valid queen permutations across rows
Space Complexity : O(N) auxiliary space for the 1D placement array and recursion call stack (excluding output boards)
============================================================
*/

class Solution {
public:
    bool issafe(vector<int>& p, int c, int r) {
        for (int i = 0; i < r; i++) {
            if (p[i] == c || abs(r - i) == abs(c - p[i])) {
                return false;
            }
        }
        return true;
    }

    void nqueen(vector<int>& p, vector<vector<string>>& ans, int r) {
        if (r == p.size()) {
            vector<string> board(p.size(), string(p.size(), '.'));

            for (int i = 0; i < p.size(); i++) {
                board[i][p[i]] = 'Q';
            }

            ans.push_back(board);
            return;
        }

        for (int c = 0; c < p.size(); c++) {
            if (issafe(p, c, r)) {
                p[r] = c;
                nqueen(p, ans, r + 1);
                p[r] = -1;
            }
        }
    }

    vector<vector<string>> solveNQueens(int n) {
        vector<vector<string>> ans;
        vector<int> p(n, -1);
        nqueen(p, ans, 0);
        return ans;
    }
};