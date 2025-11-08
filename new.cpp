#include <iostream>
using namespace std;

int computeSubarrayXorSum(int arr[], int size) {
    int result = 0;
    int powerOfTwo = 1;

    // Iterate over 30 bits (assuming 32-bit integers, skip sign bit)
    for (int bit = 0; bit < 30; ++bit) {
        int oddCount = 0;
        bool flip = false;

        // First pass: count subarrays where the current bit is set an odd number of times
        for (int i = 0; i < size; ++i) {
            if (arr[i] & (1 << bit))
                flip = !flip;
            if (flip)
                oddCount++;
        }

        // Second pass: update result based on contribution of current bit
        for (int i = 0; i < size; ++i) {
            result += powerOfTwo * oddCount;

            if (arr[i] & (1 << bit))
                oddCount = size - i - oddCount;
        }

        powerOfTwo <<= 1; // Move to next bit
    }

    return result;
}

int main() {
    int arr[] = {2,3,5};
    int n = sizeof(arr) / sizeof(arr[0]);

    cout << computeSubarrayXorSum(arr, n) << endl;
    return 0;
}
