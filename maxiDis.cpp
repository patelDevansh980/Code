#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s1, s2;
    getline(cin, s1);
    getline(cin, s2);

    int m = s1.size(), n = s2.size();
    vector<vector<int>> dp(m+1, vector<int>(n+1));

    // base cases
    for(int i = 0; i <= m; i++) dp[i][0] = i;
    for(int j = 0; j <= n; j++) dp[0][j] = j;

    // fill DP table
    for(int i = 1; i <= m; i++){
        for(int j = 1; j <= n; j++){
            if(s1[i-1] == s2[j-1]) {
                dp[i][j] = dp[i-1][j-1];
            } else {
                dp[i][j] = 1 + min({ dp[i-1][j],    // delete
                                     dp[i][j-1],    // insert
                                     dp[i-1][j-1]   // replace
                                   });
            }
        }
    }

    int ops = dp[m][n];
    const int INITIAL_DISCOUNT = 5000;
    int finalDiscount = INITIAL_DISCOUNT - ops;
    if(finalDiscount < 0) finalDiscount = 0;

    cout << finalDiscount << "\n";
    return 0;
}
