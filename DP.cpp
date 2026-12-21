/*
Problem Link : https://leetcode.com/problems/dungeon-game/description/
idea : path sum Dp
Instead of building dp from 0,0 to n-1,m-1;
build from n-1,m-1 to 0,0

class Solution {
public:
    int calculateMinimumHP(vector<vector<int>>& a) {
        int n=a.size();
        int m=a[0].size();

        vector<vector<int> > dp(n + 1, vector<int>(m + 1, 1e9));
        dp[n][m - 1] = 1;
        dp[n - 1][m] = 1;

        for(int i=n-1;i>=0;i--){
            for(int j=m-1;j>=0;j--){
                int val = min(dp[i+1][j],dp[i][j+1]) - a[i][j];

                dp[i][j]=val<=0?1:val;
            }
        }
    return dp[0][0];

    }
};


*/
class Solution {
public:
    int calculateMinimumHP(vector<vector<int>>& a) {
        int n=a.size();
        int m=a[0].size();

        vector<vector<int> > dp(n + 1, vector<int>(m + 1, 1e9));
        dp[n][m - 1] = 1;
        dp[n - 1][m] = 1;

        for(int i=n-1;i>=0;i--){
            for(int j=m-1;j>=0;j--){
                int val = min(dp[i+1][j],dp[i][j+1]) - a[i][j];

                dp[i][j]=val<=0?1:val;
            }
        }
    return dp[0][0];

    }
};

/*
https://atcoder.jp/contests/dp/tasks/dp_d
1. Problem Overview & Constraints
- Goal: Given N items (each with a weight w_i and value v_i) and a knapsack with maximum capacity W, select a subset of items to maximize the total value without exceeding the weight limit W.
- Constraints & Overflow Tip: N <= 100, W <= 10^5, and item values v_i <= 10^9. Use long long to prevent integer overflow since the total value can exceed a 32-bit integer

4. Dynamic Programming (2D Tabulation)
- DP State: dp[i][j] represents the maximum value achievable using the first i items with a total weight capacity of at most j.
- Intuition (Cricket Analogy): If a team needs to score j runs and the i-th player gets out on 0 (not pick), the remaining i - 1 players must score all j runs (dp[i-1][j]). If the player contributes x runs (pick), they add their value and ask the remaining i - 1 players to cover the remaining capacity (dp[i-1][j - weight[i]]).
- Base Case: If there are 0 items (i = 0) or 0 capacity (j = 0), the maximum value is 0.
- Complexity: Time O(N * W), Space O(N * W).

5. Space Optimization (2D to 1D Array)
- Computing row i only depends on the immediately previous row (i - 1).
- Use a single 1D array dp[j] of size W + 1 to reduce space complexity to O(W) while keeping time complexity at O(N * W).
- Reverse Iteration Trick: For each item, the inner loop for weight j must run backward (from W down to weight[i]). Iterating left-to-right overwrites earlier values and allows the same item to be picked multiple times (turning the problem into an Unbounded Knapsack).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, W;
    cin >> n >> W;

    vector<int> weight(n), value(n);
    for (int i = 0; i < n; i++) {
        cin >> weight[i] >> value[i];
    }

    vector<long long> dp(W + 1, 0);

    for (int i = 0; i < n; i++) {
        // Process weights in reverse to avoid overwriting
        for (int j = W; j >= weight[i]; j--) {
            dp[j] = max(dp[j], dp[j - weight[i]] + value[i]);
        }
    }

    cout << dp[W];

    return 0;
}


*/

/*
https://codeforces.com/contest/687/problem/C

1. Problem Overview
- Scenario: Pari has N coins with given values and wants to buy a chocolate costing K from Arya. She picks a subset of coins whose sum is exactly K and gives those coins to Arya.
- Goal: Find all possible values x such that Arya can form a subset sum of x using only the coins she received from Pari (a "subset of a subset" sum problem).
- Output: Print the total count of such valid x values followed by all valid x values in ascending order.

2. Core Intuition (0/1 Knapsack Extension)
- Trying every combination via brute-force recursion leads to an exponential O(2^N) complexity because each coin has pick/not-pick choices.
- The problem extends the classic 0/1 Knapsack / Subset Sum pattern with one extra nested layer: for every coin,
 decide whether to include it in Pari's subset (summing to j), and if so, whether to also include it in Arya's subset (summing to x).
- Since any subset sum inside a subset of total sum K cannot exceed K, both j and x are bounded between 0 and K.

subset sum s containing a sub-subset sum x using the coins processed so far.
- Base Case: dp[0][0] = true.
- Reverse Iteration Trick: For each coin c, iterate s backward from K down to c (and x from K down to 0) to avoid overwriting states from the previous coin and reusing the same coin multiple times.
- Transitions: Whenever dp[s - c][x] is true:
  - Mark dp[s][x] = true (include coin c in Pari's subset only).
  - If x + c <= K, mark dp[s][x + c] = true (include coin c in both subsets).
- Answer: Collect all x in [0, K] where dp[K][x] is true.
- Complexity: Time O(N * K^2), Space O(K^2)


*/
