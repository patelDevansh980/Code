#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int INF = 1e9;
const ll LINF = 1e18;

vector<vector<int>> tree;
vector<int> taxes;
vector<ll> dp0, dp1; // dp0[u]: best when u NOT halved, dp1[u]: best when u IS halved
vector<bool> selected;
vector<vector<int>> journeysList;

// Step 1: Find path between two nodes (simple DFS)
bool dfsFind(int u, int par, int target, vector<int>& path) {
    if (u == target) {
        path.push_back(u);
        return true;
    }
    for (int v : tree[u]) {
        if (v != par) {
            if (dfsFind(v, u, target, path)) {
                path.push_back(u);
                return true;
            }
        }
    }
    return false;
}

// Step 2: DP to choose which nodes to halve (Maximum Weight Independent Set on Tree)
pair<ll, ll> dfsDP(int u, int par) {
    ll notTaken = 0;
    ll taken = taxes[u] / 2; // halve if taken

    for (int v : tree[u]) {
        if (v != par) {
            auto p = dfsDP(v, u);
            ll nt = p.first;
            ll t = p.second;
            notTaken += max(nt, t);
            taken += dp0[v];
        }
    }

    dp0[u] = notTaken;
    dp1[u] = taken;
    return {notTaken, taken};
}

// Step 3: Mark which nodes are halved
void dfsMark(int u, int par, bool take) {
    if (take) {
        selected[u] = true;
        for (int v : tree[u]) {
            if (v != par) {
                dfsMark(v, u, false);
            }
        }
    } else {
        for (int v : tree[u]) {
            if (v != par) {
                if (dp1[v] > dp0[v])
                    dfsMark(v, u, true);
                else
                    dfsMark(v, u, false);
            }
        }
    }
}

int minimumTotalTax(int n, vector<vector<int>> paths, vector<int> tax, vector<vector<int>> journeys) {
    tree.resize(n);
    taxes = tax;
    for (auto& p : paths) {
        int u = p[0], v = p[1];
        tree[u].push_back(v);
        tree[v].push_back(u);
    }

    dp0.assign(n, 0);
    dp1.assign(n, 0);
    selected.assign(n, false);
    journeysList = journeys;

    // Step 1: DP to decide best nodes to halve
    auto p0 = dfsDP(0, -1);
    ll nt0 = p0.first;
    ll t0 = p0.second;
    ll best = max(nt0, t0);

    if (t0 > nt0) {
        dfsMark(0, -1, true);
    } else {
        dfsMark(0, -1, false);
    }

    // Step 2: For each journey, find path and sum taxes
    ll totalTax = 0;
    for (auto& journey : journeys) {
        int start = journey[0];
        int end = journey[1];
        vector<int> path;
        dfsFind(start, -1, end, path);

        for (int node : path) {
            if (selected[node]) {
                totalTax += taxes[node] / 2;
            } else {
                totalTax += taxes[node];
            }
        }
    }

    return totalTax;
}

int main() {
    int n;
    cin >> n;
    int x;
    cin >> x;
    vector<vector<int>> paths(x);
    for (int i = 0; i < x; i++) {
        int a, b;
        cin >> a >> b;
        paths[i] = {a, b};
    }
    int y;
    cin >> y;
    vector<int> tax(y);
    for (int i = 0; i < y; i++) {
        cin >> tax[i];
    }
    int z;
    cin >> z;
    vector<vector<int>> journeys(z);
    for (int i = 0; i < z; i++) {
        int u, v;
        cin >> u >> v;
        journeys[i] = {u, v};
    }

    cout << minimumTotalTax(n, paths, tax, journeys) << endl;
    return 0;
}
