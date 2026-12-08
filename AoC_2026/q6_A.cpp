#include "functions.h"
#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <queue>
#include <unordered_map>
#include <unordered_set>
#include <climits>

using namespace std;

unordered_map<int, vector<int>> buildAdjacencyList(const vector<vector<char>>& data) {
    unordered_map<int, unordered_set<int>> temp_adj;

    for (const auto& row : data) {
        string line(row.begin(), row.end());
        size_t dash_pos = line.find('-');
        if (dash_pos == string::npos) continue;

        int u = stoi(line.substr(0, dash_pos));
        temp_adj[u];

        size_t start = dash_pos + 1;
        while (start < line.size()) {
            size_t comma_pos = line.find(',', start);
            string token = (comma_pos == string::npos)
                               ? line.substr(start)
                               : line.substr(start, comma_pos - start);

            if (!token.empty()) {
                int v = stoi(token);
                temp_adj[u].insert(v);
                temp_adj[v].insert(u); // Remove this line if the graph is directed
            }

            if (comma_pos == string::npos) break;
            start = comma_pos + 1;
        }
    }

    unordered_map<int, vector<int>> adj;
    adj.reserve(temp_adj.size());
    for (auto& [node, neighbors] : temp_adj) {
        adj[node] = vector<int>(neighbors.begin(), neighbors.end());
    }

    return adj;
}

vector<int> findGraphCenter(const unordered_map<int, vector<int>>& adj) {
    int n = adj.size();
    if (n == 0) return {};

    unordered_map<int, int> eccentricities;
    int min_ecc = INT_MAX;

    for (const auto& [start, _] : adj) {
        unordered_map<int, int> dist;
        dist.reserve(n);
        queue<int> q;

        dist[start] = 0;
        q.push(start);

        int max_dist = 0;

        while (!q.empty()) {
            int curr = q.front();
            q.pop();

            int curr_dist = dist[curr];
            max_dist = max(max_dist, curr_dist);

            for (int neighbor : adj.at(curr)) {
                if (dist.find(neighbor) == dist.end()) {
                    dist[neighbor] = curr_dist + 1;
                    q.push(neighbor);
                }
            }
        }

        if ((int)dist.size() == n) {
            eccentricities[start] = max_dist;
            min_ecc = min(min_ecc, max_dist);
        }
    }

    if (min_ecc == INT_MAX) return {};

    vector<int> center;
    for (const auto& [node, ecc] : eccentricities) {
        if (ecc == min_ecc) {
            center.push_back(node);
        }
    }

    sort(center.begin(), center.end());
    return center;
}

int main() {
    vector<vector<char>> data = read("input_AoC_26_q6.txt");

    unordered_map<int, vector<int>> adj = buildAdjacencyList(data);
    vector<int> middle_nodes = findGraphCenter(adj);

    cout << "Middle node(s): ";
    for (int node : middle_nodes) {
        cout << node << " ";
    }
    cout << endl;

    return 0;
}