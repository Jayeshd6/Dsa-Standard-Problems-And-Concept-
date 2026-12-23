/*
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
*/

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


/*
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
*/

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


/*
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
*/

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
/*
================================================================================
4. School Photo (Adjacent Swap / Unevenness DP)
================================================================================

Problem Overview & Constraints:
- Given n students in a row with heights a[0..n-1].
- Each student may stay in their seat or move to an adjacent seat (|i - j| <= 1),
  moving simultaneously so every seat still has exactly one student.
- Goal: Minimize the unevenness = sum(|b[i] - b[i+1]|) for i from 0 to n - 2.
- Constraints: sum(n) <= 2 * 10^5, 1 <= a[i] <= 10^9.
- Overflow Tip: Use long long (#define int long long) since the sum can exceed
  a 32-bit integer.

Key Observation:
- Any valid permutation where |i - j| <= 1 decomposes exclusively into
  disjoint fixed positions (stay put) and disjoint adjacent swaps (swap i-1, i).
  No student can shift by 2 or more, so larger cycles are impossible.

DP State Definition:
- dp[i][0] = minimum unevenness for prefix [0..i] if student i STAYS at seat i.
- dp[i][1] = minimum unevenness for prefix [0..i] if students (i-1, i) SWAP
             (seat i-1 holds a[i], and seat i holds a[i-1]).

Base Cases:
- dp[0][0] = 0, dp[0][1] = 0
- dp[1][0] = |a[0] - a[1]|
- dp[1][1] = |a[0] - a[1]|

Transitions (for i from 2 to n - 1):
1. dp[i][0] (seat i holds a[i]):
   - From dp[i-1][0]: seat i-1 holds a[i-1] -> dp[i-1][0] + |a[i] - a[i-1]|
   - From dp[i-1][1]: seat i-1 holds a[i-2] -> dp[i-1][1] + |a[i] - a[i-2]|

2. dp[i][1] (seat i-1 holds a[i], seat i holds a[i-1]):
   - Internal cost between seat i-1 and seat i is always |a[i] - a[i-1]|.
   - From dp[i-2][0]: seat i-2 holds a[i-2] -> dp[i-2][0] + |a[i] - a[i-2]| + |a[i] - a[i-1]|
   - From dp[i-2][1] (if i >= 3): seat i-2 holds a[i-3] -> dp[i-2][1] + |a[i] - a[i-3]| + |a[i] - a[i-1]|

Answer:
- min(dp[n - 1][0], dp[n - 1][1])

Complexity:
- Time  : O(n) per test case
- Space : O(n)
*/

#include <bits/stdc++.h>
using namespace std;

#define int long long

void solve() {
    int n;
    cin >> n;

    vector<int> a(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    vector<vector<int>> dp(n, vector<int>(2, 0));

    dp[0][0] = 0;
    dp[0][1] = 0;
    dp[1][0] = abs(a[0] - a[1]);
    dp[1][1] = abs(a[0] - a[1]);

    for (int i = 2; i < n; i++) {
        dp[i][0] = min(
            dp[i - 1][0] + abs(a[i] - a[i - 1]),
            dp[i - 1][1] + abs(a[i] - a[i - 2])
        );

        dp[i][1] = dp[i - 2][0] + abs(a[i] - a[i - 1]) + abs(a[i] - a[i - 2]);
        if (i >= 3) {
            dp[i][1] = min(
                dp[i][1],
                dp[i - 2][1] + abs(a[i] - a[i - 3]) + abs(a[i] - a[i - 1])
            );
        }
    }

    cout << min(dp[n - 1][0], dp[n - 1][1]) << "\n";
}

int32_t main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t = 1;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}

/*
================================================================================
5. Counting Towers (CSES Dynamic Programming)
Problem Link    : https://cses.fi/problemset/task/2413
Video Reference : https://www.youtube.com/watch?v=4h9By4knfFM
================================================================================

Problem Overview & Constraints:
- Goal: Build a tower of fixed width 2 and height n using an unlimited supply
  of rectangular blocks with integer dimensions (variable height).
- Count the number of distinct-looking towers modulo 10^9 + 7.
  (Mirrored/rotated towers are counted separately if they look different.)
- Constraints: t test cases (1 <= t <= 100), height n <= 10^6.
- Key Tip: Precompute the DP table ONCE up to MAXN = 10^6 and answer each
  test case in O(1) time to avoid TLE.

Key Observation (2 States):
- Even though block heights are variable, the width is fixed at 2. Therefore,
  any horizontal row at height i can only have one of two configurations:
  1. Separate (State 0): Two separate blocks of width 1 side by side.
  2. Joined   (State 1): One single block of width 2 spanning the full width.

Transitions (Extend vs. Don't Extend from row i-1 to row i):
1. To end at row i in Separate state (dp[i][0]):
   - From Separate (dp[i-1][0]): 4 ways
     (both extend, left extends only, right extends only, neither extends).
   - From Joined   (dp[i-1][1]): 1 way
     (the width-2 block closes, and two new width-1 blocks start).
   -> dp[i][0] = (4 * dp[i-1][0] + dp[i-1][1]) % MOD

2. To end at row i in Joined state (dp[i][1]):
   - From Joined   (dp[i-1][1]): 2 ways
     (width-2 block extends, or closes and a new width-2 block starts).
   - From Separate (dp[i-1][0]): 1 way
     (both width-1 blocks close, and a new width-2 block starts).
   -> dp[i][1] = (2 * dp[i-1][1] + dp[i-1][0]) % MOD

Base Case (height = 1):
- dp[1][0] = 1 (two 1x1 blocks)
- dp[1][1] = 1 (one 2x1 block)

Answer:
- (dp[n][0] + dp[n][1]) % MOD

Complexity:
- Time  : O(MAXN + t) with precomputation
- Space : O(MAXN) for storing precomputed answers
================================================================================
*/

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1e6;
const long long MOD = 1e9 + 7;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Space-optimized rolling variables + precomputed answers
    vector<long long> totalWays(MAXN + 1, 0);

    long long separate = 1; // width-1 blocks side by side (state 0)
    long long joined = 1;   // single width-2 block (state 1)
    totalWays[1] = (separate + joined) % MOD;

    for (int i = 2; i <= MAXN; i++) {
        long long newSeparate = (4 * separate + joined) % MOD;
        long long newJoined = (2 * joined + separate) % MOD;

        separate = newSeparate;
        joined = newJoined;
        totalWays[i] = (separate + joined) % MOD;
    }

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        cout << totalWays[n] << "\n";
    }

    return 0;
}
