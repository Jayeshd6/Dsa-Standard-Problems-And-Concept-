================================================================================
1. Dungeon Game (LeetCode 174)
Problem Link : https://leetcode.com/problems/dungeon-game/description/
================================================================================

Idea:
- Path Sum DP (Reverse DP): Instead of building the DP table from (0, 0) to
  (n-1, m-1), build it backward from (n-1, m-1) to (0, 0).

Base Case:
- Pad the DP table to (n + 1) x (m + 1) initialized with 1e9.
- Set dp[n][m - 1] = 1 and dp[n - 1][m] = 1 so the destination cell (n-1, m-1)
  requires at least 1 HP after leaving it.

Transition:
- val = min(dp[i + 1][j], dp[i][j + 1]) - a[i][j]
- dp[i][j] = (val <= 0) ? 1 : val

Complexity:
- Time  : O(n * m)
- Space : O(n * m)

Code (C++):
class Solution {
public:
    int calculateMinimumHP(vector<vector<int>>& a) {
        int n = a.size();
        int m = a[0].size();

        vector<vector<int>> dp(n + 1, vector<int>(m + 1, 1e9));
        dp[n][m - 1] = 1;
        dp[n - 1][m] = 1;

        for (int i = n - 1; i >= 0; i--) {
            for (int j = m - 1; j >= 0; j--) {
                int val = min(dp[i + 1][j], dp[i][j + 1]) - a[i][j];
                dp[i][j] = (val <= 0) ? 1 : val;
            }
        }
        return dp[0][0];
    }
};


================================================================================
2. Knapsack 1 (AtCoder DP - D)
Problem Link    : https://atcoder.jp/contests/dp/tasks/dp_d
Video Reference : https://www.youtube.com/watch?v=MWJBkqoYOzM
================================================================================

Problem Overview & Constraints:
- Given N items (each with weight w_i and value v_i) and a knapsack with
  capacity W, select a subset of items to maximize total value without
  exceeding W.
- Constraints: N <= 100, W <= 10^5, v_i <= 10^9. Use long long to prevent
  32-bit integer overflow.

Why Greedy Fails:
- Sorting by value-to-weight ratio makes locally optimal choices without
  considering future consequences.
- Example: W = 8, weights [3, 4, 5], values [30, 50, 60]. Greedy picks weight
  4 (value 50) and weight 3 (value 30) for a total of 80, whereas picking
  weights 3 and 5 gives 90.

Brute-Force Recursion:
- Each item has two choices: pick (1) or not pick (0), giving O(2^N) time
  complexity (causes TLE).

2D Tabulation Intuition:
- dp[i][j] represents the maximum value achievable using the first i items
  with capacity at most j.
- Cricket Analogy: To score j runs, if the i-th player gets out on 0 (not pick),
  the remaining i - 1 players score j (dp[i-1][j]). If the player contributes
  (pick), add their value and cover the remaining capacity
  (dp[i-1][j - weight[i]]).
- Base Case: dp[0][j] = 0 and dp[i][0] = 0.
- Complexity: Time O(N * W) | Space O(N * W).

Space Optimization (2D -> 1D Array):
- Row i only depends on row i - 1. Use a single 1D array dp[j] of size W + 1.
- Reverse Iteration Trick: Iterate j backward from W down to weight[i] so you
  read previous-row values without overwriting them. Iterating left-to-right
  allows reusing the same item multiple times (Unbounded Knapsack).
- Complexity: Time O(N * W) | Space O(W).

Code (C++):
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

    cout << dp[W] << "\n";

    return 0;
}


================================================================================
3. The Values You Can Make (Codeforces 687C)
Problem Link    : https://codeforces.com/contest/687/problem/C
Video Reference : https://www.youtube.com/watch?v=GRSEzg-arlI
================================================================================

Problem Overview:
- Pari has N coins and buys a chocolate costing K using a subset of coins
  summing to exactly K, then gives those coins to Arya.
- Goal: Find all possible values x such that Arya can form a subset sum of x
  using only the coins she received (a "subset of a subset" sum problem).
- Output the count of valid x values, followed by all valid x values in
  ascending order.

Core Intuition (0/1 Knapsack Extension):
- For every coin c, decide whether to include it in Pari's subset (summing to
  s), and if so, whether to also include it in Arya's subset (summing to x).
- Both s and x are bounded in [0, K].

3D DP Approach:
- dp[i][j][x] is true if using the first i coins, we can form a subset sum j
  containing a sub-subset sum x. Base case: dp[0][0][0] = true.
  1. Don't pick coin c: dp[i-1][j][x]
  2. Pick coin c for Pari's subset only: if j >= c and dp[i-1][j - c][x] is true
  3. Pick coin c for both subsets: if j >= c, x >= c, and dp[i-1][j - c][x - c] is true
- Complexity: Time O(N * K^2) | Space O(N * K^2).

2D DP Space Optimization (3D -> 2D):
- Drop the coin dimension i. dp[s][x] is true if we can form a subset sum s
  containing a sub-subset sum x using the coins processed so far.
- Base Case: dp[0][0] = true.
- Reverse Iteration Trick: For each coin c, iterate s backward from K down to c,
  and x from K down to 0, to avoid reusing the same coin.
- Transitions: Whenever dp[s - c][x] is true:
  - Mark dp[s][x] = true (include coin c in Pari's subset only).
  - If x + c <= K, mark dp[s][x + c] = true (include coin c in both subsets).
- Answer: Collect all x in [0, K] where dp[K][x] is true.
- Complexity: Time O(N * K^2) | Space O(K^2).

Code (C++):
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<int> coins(n);
    for (int i = 0; i < n; i++) {
        cin >> coins[i];
    }

    vector<vector<bool>> dp(k + 1, vector<bool>(k + 1, false));
    dp[0][0] = true;

    for (int c : coins) {
        for (int s = k; s >= c; s--) {
            for (int x = k; x >= 0; x--) {
                if (dp[s - c][x]) {
                    dp[s][x] = true;
                    if (x + c <= k) {
                        dp[s][x + c] = true;
                    }
                }
            }
        }
    }

    vector<int> result;
    for (int x = 0; x <= k; x++) {
        if (dp[k][x]) {
            result.push_back(x);
        }
    }

    cout << result.size() << "\n";
    for (int x : result) {
        cout << x << " ";
    }
    cout << "\n";

    return 0;
}
