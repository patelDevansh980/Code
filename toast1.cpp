#include <bits/stdc++.h>
#include <cmath>
using namespace std;
const int MOD = 1e9 + 7;

// Function to calculate (base^exp) % MOD using modular exponentiation
long long mod_pow(long long base, long long exp, long long mod) {
    long long result = 1;
    base = base % mod;  // In case the base is larger than mod
    while (exp > 0) {
        if (exp % 2 == 1) {
            result = (result * base) % mod;
        }
        base = (base * base) % mod;
        exp /= 2;
    }
    return result;
}

// Function to solve the problem
int solve(int n, int fin) {
    if (n == 0) {
        return 1;
    }
    
    // Calculate exp = (3^n - 1) / 2
    long long exp = (pow(3, n) - 1) / 2;
    
    // Calculate 4^exp % MOD
    return mod_pow(4, exp, MOD);
}

int main() {
    int n;
    int fin;
    
    // Read input
    cin >> n >> fin;
    
    // Output the result
    std::cout << solve(n, fin) << std::endl;
    
    return 0;
}