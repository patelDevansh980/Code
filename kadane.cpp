#include <bits/stdc++.h>
using namespace std;
#define MOD 1000000007

vector<long> additionPair(vector<vector<int>> store) {
    vector<long> res;
    
    for (auto &range : store) {
        int a = range[0];
        int b = range[1];
        long ans = 0;
        
        int size = b - a + 1;
        vector<int> nums(size);
        vector<int> masks(size);
        
        for (int i = 0; i < size; ++i) {
            nums[i] = a + i;
            masks[i] = nums[i];
        }
        
        unordered_map<int, int> freq;
        for (int i = 0; i < size; ++i) {
            freq[masks[i]]++;
        }
        
        for (auto it1 = freq.begin(); it1 != freq.end(); ++it1) {
            for (auto it2 = freq.begin(); it2 != freq.end(); ++it2) {
                if ((it1->first & it2->first) == 0) {
                    ans = (ans + (1LL * it1->second * it2->second) % MOD) % MOD;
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
