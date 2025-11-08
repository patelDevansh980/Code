#include <bits/stdc++.h>
using namespace std;
#define MOD 1000000007

// Function to calculate the number of valid pairs for each query range [a, b]
vector<long> additionPair(vector<vector<int>> store) {
    vector<long> res;
    
    for (auto &range : store) {
        int a = range[0];
        int b = range[1];
        long ans = 0;
        
        // Count the number of occurrences for each number in the range
        unordered_map<int, int> freq;
        for (int i = a; i <= b; ++i) {
            freq[i]++;
        }
        
        // For each pair of distinct numbers (x, y), check if x & y == 0
        for (auto it1 = freq.begin(); it1 != freq.end(); ++it1) {
            for (auto it2 = freq.begin(); it2 != freq.end(); ++it2) {
                // If x & y == 0, count the pair
                if ((it1->first & it2->first) == 0) {
                    if (it1 == it2) {
                        // If the numbers are the same, we count the pairs as combinations (freq[i] * (freq[i] - 1) / 2)
                        ans = (ans + (1LL * it1->second * (it1->second - 1) / 2) % MOD) % MOD;
                    } else {
                        // If the numbers are different, simply multiply their frequencies
                        ans = (ans + (1LL * it1->second * it2->second) % MOD) % MOD;
                    }
                }
            }
        }
        
        res.push_back(ans);
    }
    
    return res;
}

int main() {
    int n;
    cin >> n;
    
    vector<vector<int>> store(n, vector<int>(2));
    for (int i = 0; i < n; ++i) {
        cin >> store[i][0] >> store[i][1];
    }
    
    vector<long> result = additionPair(store);
    for (auto val : result) {
        cout << val << endl;
    }
    return 0;
}
