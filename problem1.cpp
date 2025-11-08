#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
#include <queue>

using namespace std;

// Utility function for DFS traversal to get the path between two nodes.
bool dfs(int node, int target, vector<vector<int>>& graph, vector<int>& parent) {
    if (node == target) return true;

    for (int neighbor : graph[node]) {
        if (parent[neighbor] == -1) {
            parent[neighbor] = node;
            if (dfs(neighbor, target, graph, parent)) return true;
        }
    }
    return false;
}

// Calculate total tax along the path with halving logic for start and end nodes.
int calculate_tax_sum(const vector<int>& tax, const vector<int>& path_nodes) {
    int sum = 0;
    for (int i = 0; i < path_nodes.size(); ++i) {
        int node = path_nodes[i];
        // Halve the tax for the start and end nodes of the journey
        if (i == 0 || i == path_nodes.size() - 1) {
            sum += tax[node] / 2;
        } else {
            sum += tax[node];
        }
    }
    return sum;
}

vector<int> find_path(int start, int end, vector<vector<int>>& graph, vector<int>& parent) {
    vector<int> path;
    int current = end;
    while (current != -1) {
        path.push_back(current);
        current = parent[current];
    }
    reverse(path.begin(), path.end());
    return path;
}

int minimize_total_tax(int n, vector<vector<int>>& graph, vector<int>& tax, vector<pair<int, int>>& journeys) {
    int total_tax = 0;

    // Iterate over each journey.
    for (auto& journey : journeys) {
        int start = journey.first;
        int end = journey.second;

        vector<int> parent(n, -1);
        parent[start] = -2;  // Mark start node as visited.
        
        // Find the path from start to end using DFS.
        dfs(start, end, graph, parent);
        vector<int> path_nodes = find_path(start, end, graph, parent);

        // Calculate the tax sum for this path.
        total_tax += calculate_tax_sum(tax, path_nodes);
    }

    return total_tax;
}

int main() {
    int n, x, y, z;

    // Reading input
    cin >> n;  // Number of nodes (toll plazas)
    cin >> x;  // Number of edges (paths)

    vector<vector<int>> graph(n);
    for (int i = 0; i < x; ++i) {
        int a, b;
        cin >> a >> b;
        graph[a].push_back(b);
        graph[b].push_back(a);
    }

    cin >> y;  // Number of nodes in tax array
    vector<int> tax(n, 0);  // Initialize all taxes to 0 initially.
    for (int i = 0; i < y; ++i) {
        int node, t;
        cin >> node >> t;
        tax[node] = t;
    }

    cin >> z;  // Number of journeys
    vector<pair<int, int>> journeys(z);
    for (int i = 0; i < z; ++i) {
        cin >> journeys[i].first >> journeys[i].second;
    }

    // Solve the problem
    int result = minimize_total_tax(n, graph, tax, journeys);
    cout << "Minimum Total Tax: " << result << endl;

    return 0;
}