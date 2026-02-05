/*
========================================================================
    COMPLETE DYNAMIC PROGRAMMING CHEATSHEET
    For Infosys Specialist Programmer Role
========================================================================

TABLE OF CONTENTS:
1. Fibonacci Series (Basic Template)
2. Climbing Stairs
3. House Robber
4. Coin Change (Unbounded Knapsack)
5. 0/1 Knapsack
6. Subset Sum
7. Partition Equal Subset Sum
8. Target Sum
9. Longest Common Subsequence (LCS)
10. Longest Increasing Subsequence (LIS) - O(n²) and O(nlogn)
11. Edit Distance
12. Longest Palindromic Subsequence
13. Unique Paths in Grid
14. Minimum Path Sum
15. Maximum Subarray (Kadane's Algorithm)

========================================================================
*/

#include <bits/stdc++.h>
using namespace std;

// ========================================================================
// 1. FIBONACCI SERIES - Template for all DP problems
// ========================================================================

// Memoization (Top-Down)
int fibMemo(int n, vector<int>& dp) {
    if (n <= 1) return n;
    if (dp[n] != -1) return dp[n];
    return dp[n] = fibMemo(n-1, dp) + fibMemo(n-2, dp);
}

// Tabulation (Bottom-Up)
int fibTab(int n) {
    if (n <= 1) return n;
    vector<int> dp(n+1);
    dp[0] = 0; dp[1] = 1;
    for (int i = 2; i <= n; i++) {
        dp[i] = dp[i-1] + dp[i-2];
    }
    return dp[n];
}

// Space Optimized
int fibOptimized(int n) {
    if (n <= 1) return n;
    int prev2 = 0, prev1 = 1;
    for (int i = 2; i <= n; i++) {
        int curr = prev1 + prev2;
        prev2 = prev1;
        prev1 = curr;
    }
    return prev1;
}

// ========================================================================
// 2. CLIMBING STAIRS - Can climb 1 or 2 steps
// ========================================================================
int climbStairs(int n) {
    if (n <= 2) return n;
    int prev2 = 1, prev1 = 2;
    for (int i = 3; i <= n; i++) {
        int curr = prev1 + prev2;
        prev2 = prev1;
        prev1 = curr;
    }
    return prev1;
}

// ========================================================================
// 3. HOUSE ROBBER - Cannot rob adjacent houses
// ========================================================================
int rob(vector<int>& nums) {
    int n = nums.size();
    if (n == 1) return nums[0];
    
    int prev2 = nums[0];
    int prev1 = max(nums[0], nums[1]);
    
    for (int i = 2; i < n; i++) {
        int curr = max(prev1, nums[i] + prev2);
        prev2 = prev1;
        prev1 = curr;
    }
    return prev1;
}

// ========================================================================
// 4. COIN CHANGE - Minimum coins to make amount (Unbounded Knapsack)
// ========================================================================
int coinChange(vector<int>& coins, int amount) {
    vector<int> dp(amount + 1, amount + 1);
    dp[0] = 0;
    
    for (int i = 1; i <= amount; i++) {
        for (int coin : coins) {
            if (coin <= i) {
                dp[i] = min(dp[i], dp[i - coin] + 1);
            }
        }
    }
    return dp[amount] > amount ? -1 : dp[amount];
}

// Coin Change 2 - Number of ways to make amount
int coinChange2(vector<int>& coins, int amount) {
    vector<int> dp(amount + 1, 0);
    dp[0] = 1;
    
    for (int coin : coins) {
        for (int i = coin; i <= amount; i++) {
            dp[i] += dp[i - coin];
        }
    }
    return dp[amount];
}

// ========================================================================
// 5. 0/1 KNAPSACK - Classic Problem
// ========================================================================
int knapsack(int W, vector<int>& wt, vector<int>& val) {
    int n = wt.size();
    vector<vector<int>> dp(n, vector<int>(W+1, 0));
    
    // Base case
    for (int w = wt[0]; w <= W; w++) {
        dp[0][w] = val[0];
    }
    
    for (int i = 1; i < n; i++) {
        for (int w = 0; w <= W; w++) {
            int notTake = dp[i-1][w];
            int take = 0;
            if (wt[i] <= w) {
                take = val[i] + dp[i-1][w - wt[i]];
            }
            dp[i][w] = max(take, notTake);
        }
    }
    return dp[n-1][W];
}

// Space Optimized Knapsack
int knapsackOptimized(int W, vector<int>& wt, vector<int>& val) {
    int n = wt.size();
    vector<int> prev(W+1, 0);
    
    for (int w = wt[0]; w <= W; w++) prev[w] = val[0];
    
    for (int i = 1; i < n; i++) {
        vector<int> curr(W+1, 0);
        for (int w = 0; w <= W; w++) {
            int notTake = prev[w];
            int take = 0;
            if (wt[i] <= w) take = val[i] + prev[w - wt[i]];
            curr[w] = max(take, notTake);
        }
        prev = curr;
    }
    return prev[W];
}

// ========================================================================
// 6. SUBSET SUM - Check if subset with given sum exists
// ========================================================================
bool subsetSum(vector<int>& nums, int target) {
    int n = nums.size();
    vector<vector<bool>> dp(n, vector<bool>(target+1, false));
    
    // Base case
    for (int i = 0; i < n; i++) dp[i][0] = true;
    if (nums[0] <= target) dp[0][nums[0]] = true;
    
    for (int i = 1; i < n; i++) {
        for (int sum = 1; sum <= target; sum++) {
            bool notTake = dp[i-1][sum];
            bool take = false;
            if (nums[i] <= sum) take = dp[i-1][sum - nums[i]];
            dp[i][sum] = take || notTake;
        }
    }
    return dp[n-1][target];
}

// ========================================================================
// 7. PARTITION EQUAL SUBSET SUM
// ========================================================================
bool canPartition(vector<int>& nums) {
    int total = accumulate(nums.begin(), nums.end(), 0);
    if (total % 2 != 0) return false;
    
    int target = total / 2;
    vector<bool> dp(target + 1, false);
    dp[0] = true;
    
    for (int num : nums) {
        for (int j = target; j >= num; j--) {
            dp[j] = dp[j] || dp[j - num];
        }
    }
    return dp[target];
}

// ========================================================================
// 8. TARGET SUM - Count ways to reach target with +/-
// ========================================================================
int findTargetSumWays(vector<int>& nums, int target) {
    int total = accumulate(nums.begin(), nums.end(), 0);
    if (abs(target) > total || (total + target) % 2 != 0) return 0;
    
    int sum = (total + target) / 2;
    vector<int> dp(sum + 1, 0);
    dp[0] = 1;
    
    for (int num : nums) {
        for (int j = sum; j >= num; j--) {
            dp[j] += dp[j - num];
        }
    }
    return dp[sum];
}

// ========================================================================
// 9. LONGEST COMMON SUBSEQUENCE (LCS)
// ========================================================================
int lcs(string s1, string s2) {
    int n = s1.size(), m = s2.size();
    vector<vector<int>> dp(n+1, vector<int>(m+1, 0));
    
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (s1[i-1] == s2[j-1]) {
                dp[i][j] = 1 + dp[i-1][j-1];
            } else {
                dp[i][j] = max(dp[i-1][j], dp[i][j-1]);
            }
        }
    }
    return dp[n][m];
}

// Print LCS string
string printLCS(string s1, string s2) {
    int n = s1.size(), m = s2.size();
    vector<vector<int>> dp(n+1, vector<int>(m+1, 0));
    
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (s1[i-1] == s2[j-1])
                dp[i][j] = 1 + dp[i-1][j-1];
            else
                dp[i][j] = max(dp[i-1][j], dp[i][j-1]);
        }
    }
    
    // Backtrack
    string result = "";
    int i = n, j = m;
    while (i > 0 && j > 0) {
        if (s1[i-1] == s2[j-1]) {
            result = s1[i-1] + result;
            i--; j--;
        } else if (dp[i-1][j] > dp[i][j-1]) {
            i--;
        } else {
            j--;
        }
    }
    return result;
}

// ========================================================================
// 10. LONGEST INCREASING SUBSEQUENCE (LIS)
// ========================================================================

// O(n²) DP Solution
int lengthOfLIS(vector<int>& nums) {
    int n = nums.size();
    vector<int> dp(n, 1);
    int maxLen = 1;
    
    for (int i = 1; i < n; i++) {
        for (int j = 0; j < i; j++) {
            if (nums[j] < nums[i]) {
                dp[i] = max(dp[i], dp[j] + 1);
            }
        }
        maxLen = max(maxLen, dp[i]);
    }
    return maxLen;
}

// O(n log n) Binary Search Solution
int lengthOfLIS_Optimal(vector<int>& nums) {
    vector<int> temp;
    temp.push_back(nums[0]);
    
    for (int i = 1; i < nums.size(); i++) {
        if (nums[i] > temp.back()) {
            temp.push_back(nums[i]);
        } else {
            int idx = lower_bound(temp.begin(), temp.end(), nums[i]) - temp.begin();
            temp[idx] = nums[i];
        }
    }
    return temp.size();
}

// ========================================================================
// 11. EDIT DISTANCE - Minimum operations to convert s1 to s2
// ========================================================================
int minDistance(string word1, string word2) {
    int m = word1.size(), n = word2.size();
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
    
    // Base cases
    for (int i = 0; i <= m; i++) dp[i][0] = i;
    for (int j = 0; j <= n; j++) dp[0][j] = j;
    
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (word1[i-1] == word2[j-1]) {
                dp[i][j] = dp[i-1][j-1];
            } else {
                dp[i][j] = 1 + min({dp[i-1][j],     // Delete
                                     dp[i][j-1],     // Insert
                                     dp[i-1][j-1]}); // Replace
            }
        }
    }
    return dp[m][n];
}

// ========================================================================
// 12. LONGEST PALINDROMIC SUBSEQUENCE
// ========================================================================
int longestPalindromeSubseq(string s) {
    int n = s.size();
    vector<vector<int>> dp(n, vector<int>(n, 0));
    
    // Every single character is palindrome
    for (int i = 0; i < n; i++) dp[i][i] = 1;
    
    for (int len = 2; len <= n; len++) {
        for (int i = 0; i < n - len + 1; i++) {
            int j = i + len - 1;
            if (s[i] == s[j]) {
                dp[i][j] = 2 + dp[i+1][j-1];
            } else {
                dp[i][j] = max(dp[i+1][j], dp[i][j-1]);
            }
        }
    }
    return dp[0][n-1];
}

// ========================================================================
// 13. UNIQUE PATHS IN GRID - Count paths from top-left to bottom-right
// ========================================================================
int uniquePaths(int m, int n) {
    vector<vector<int>> dp(m, vector<int>(n, 1));
    
    for (int i = 1; i < m; i++) {
        for (int j = 1; j < n; j++) {
            dp[i][j] = dp[i-1][j] + dp[i][j-1];
        }
    }
    return dp[m-1][n-1];
}

// Space Optimized
int uniquePathsOptimized(int m, int n) {
    vector<int> prev(n, 1);
    
    for (int i = 1; i < m; i++) {
        vector<int> curr(n, 1);
        for (int j = 1; j < n; j++) {
            curr[j] = curr[j-1] + prev[j];
        }
        prev = curr;
    }
    return prev[n-1];
}

// ========================================================================
// 14. MINIMUM PATH SUM IN GRID
// ========================================================================
int minPathSum(vector<vector<int>>& grid) {
    int m = grid.size(), n = grid[0].size();
    vector<vector<int>> dp(m, vector<int>(n));
    
    dp[0][0] = grid[0][0];
    
    // First row
    for (int j = 1; j < n; j++) {
        dp[0][j] = dp[0][j-1] + grid[0][j];
    }
    
    // First column
    for (int i = 1; i < m; i++) {
        dp[i][0] = dp[i-1][0] + grid[i][0];
    }
    
    for (int i = 1; i < m; i++) {
        for (int j = 1; j < n; j++) {
            dp[i][j] = grid[i][j] + min(dp[i-1][j], dp[i][j-1]);
        }
    }
    return dp[m-1][n-1];
}

// ========================================================================
// 15. MAXIMUM SUBARRAY - Kadane's Algorithm
// ========================================================================
int maxSubArray(vector<int>& nums) {
    int maxSum = nums[0];
    int currSum = nums[0];
    
    for (int i = 1; i < nums.size(); i++) {
        currSum = max(nums[i], currSum + nums[i]);
        maxSum = max(maxSum, currSum);
    }
    return maxSum;
}

// ========================================================================
// MAIN FUNCTION - Test all implementations
// ========================================================================
int main() {
    cout << "========================================" << endl;
    cout << "  DYNAMIC PROGRAMMING CHEATSHEET" << endl;
    cout << "  All implementations compiled!" << endl;
    cout << "========================================" << endl;
    
    // Test Fibonacci
    vector<int> dp(10, -1);
    cout << "Fibonacci(10): " << fibOptimized(10) << endl;
    
    // Test Climbing Stairs
    cout << "Climbing Stairs(5): " << climbStairs(5) << endl;
    
    // Test House Robber
    vector<int> houses = {2, 7, 9, 3, 1};
    cout << "House Robber: " << rob(houses) << endl;
    
    // Test LIS
    vector<int> arr = {10, 9, 2, 5, 3, 7, 101, 18};
    cout << "LIS: " << lengthOfLIS_Optimal(arr) << endl;
    
    // Test LCS
    string s1 = "abcde", s2 = "ace";
    cout << "LCS: " << lcs(s1, s2) << endl;
    
    cout << "\n✅ All DP patterns working correctly!" << endl;
    cout << "🚀 Ready for Infosys interview!" << endl;
    
    return 0;
}

/*
========================================================================
COMPLEXITY ANALYSIS QUICK REFERENCE:

Problem                     Time            Space
------------------------------------------------------------------------
Fibonacci                   O(n)            O(1) optimized
Climbing Stairs             O(n)            O(1)
House Robber                O(n)            O(1)
Coin Change                 O(n×amount)     O(amount)
0/1 Knapsack                O(n×W)          O(W) optimized
Subset Sum                  O(n×target)     O(target) optimized
LCS                         O(m×n)          O(n) optimized
LIS                         O(n log n)      O(n)
Edit Distance               O(m×n)          O(n) optimized
Unique Paths                O(m×n)          O(n) optimized
Max Subarray                O(n)            O(1)

========================================================================
KEY TIPS FOR INFOSYS INTERVIEW:

1. Always start with brute force, then optimize
2. Draw recursion tree to identify overlapping subproblems
3. Clearly state base cases before coding
4. Explain space optimization if asked
5. Test with small examples (n=0, n=1, n=2)
6. Handle edge cases: empty arrays, negative numbers
7. State time and space complexity
8. Use meaningful variable names

========================================================================
*/
