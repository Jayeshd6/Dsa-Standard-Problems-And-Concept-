/*
Problem Link : https://leetcode.com/problems/dungeon-game/description/
idea : path sum Dp
Instead of building dp from 0,0 to n-1,m-1;
build from n-1,m-1 to 0,0


*/
// class Solution {
// public:
//     int calculateMinimumHP(vector<vector<int>>& a) {
//         int n=a.size();
//         int m=a[0].size();

//         vector<vector<int> > dp(n + 1, vector<int>(m + 1, 1e9));
//         dp[n][m - 1] = 1;
//         dp[n - 1][m] = 1;

//         for(int i=n-1;i>=0;i--){
//             for(int j=m-1;j>=0;j--){
//                 int val = min(dp[i+1][j],dp[i][j+1]) - a[i][j];

//                 dp[i][j]=val<=0?1:val;
//             }
//         }
//     return dp[0][0];

//     }
// };