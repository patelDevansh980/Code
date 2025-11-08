#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_map>

using namespace std;

// Fenwick Tree class to support range sum queries and point updates
class FenwickTree {
public:
    FenwickTree(int size) : tree(size + 1, 0), size(size) {}

    // Update the tree with a delta value at a given index
    void update(int index, int delta) {
        while (index <= size) {
            tree[index] += delta;
            index += index & -index;
        }
    }

    // Query the prefix sum up to a given index
    int query(int index) {
        int result = 0;
        while (index > 0) {
            result += tree[index];
            index -= index & -index;
        }
        return result;
    }

private:
    vector<int> tree;
    int size;
};

// Function to solve the problem
int solve(int N, const vector<int>& heights) {
    // Coordinate compression of heights
    vector<int> sorted_heights = heights;
    sort(sorted_heights.begin(), sorted_heights.end());
    sorted_heights.erase(unique(sorted_heights.begin(), sorted_heights.end()), sorted_heights.end());
    
    unordered_map<int, int> compress_map;
    for (int i = 0; i < sorted_heights.size(); ++i) {
        compress_map[sorted_heights[i]] = i + 1;  // 1-based index for Fenwick Tree
    }

    // Compress heights to their respective indices
    vector<int> compressed_heights(N);
    for (int i = 0; i < N; ++i) {
        compressed_heights[i] = compress_map[heights[i]];
    }

    int max_val = sorted_heights.size();

    // Fenwick Trees to calculate left and right counts
    FenwickTree left_tree(max_val), right_tree(max_val);

    // Step 1: Calculate right_count for each officer (how many smaller values exist to the right)
    vector<int> right_count(N, 0);
    for (int i = N - 1; i >= 0; --i) {
        int h = compressed_heights[i];
        right_count[i] = right_tree.query(h - 1);  // Count smaller heights after officer i
        right_tree.update(h, 1);
    }

    // Step 2: Calculate left_count for each officer (how many larger values exist to the left)
    vector<int> left_count(N, 0);
    for (int i = 0; i < N; ++i) {
        int h = compressed_heights[i];
        left_count[i] = left_tree.query(max_val) - left_tree.query(h);  // Count larger heights before officer i
        left_tree.update(h, 1);
    }

    // Step 3: Calculate valid triplets
    int result = 0;
    for (int i = 1; i < N - 1; ++i) {
        result += left_count[i] * right_count[i];
    }

    return result;
}

int main() {
    int N;
    cin >> N;

    vector<int> heights(N);
    for (int i = 0; i < N; ++i) {
        cin >> heights[i];
    }

    // Output the result
    cout << solve(N, heights) << endl;

    return 0;
}