#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> arr(n);
    int S = 0;
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
        S += arr[i];
    }

    bitset<100001> dp;
    dp[0] = 1;
    for (int t : arr) {
        dp |= (dp << t);
    }

    int half = S / 2;
    for (int s = half; s >= 0; s--) {
        if (dp[s]) {
            cout << max(s, S - s) << "\n";
            break;
        }
    }

    return 0;
}
