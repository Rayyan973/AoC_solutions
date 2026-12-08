#include "functions.h"
#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>

using namespace std;

struct GridPos {
    long long x, y;
};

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
                temp_adj[v].insert(u);
            }

            if (comma_pos == string::npos) break;
            start = comma_pos + 1;
        }
    }

    unordered_map<int, vector<int>> adj;
    for (auto& [node, neighbors] : temp_adj) {
        adj[node] = vector<int>(neighbors.begin(), neighbors.end());
    }
    return adj;
}

// Reconstructs arbitrary 2D grid coordinates (0..W-1, 0..H-1) from the graph
unordered_map<int, GridPos> reconstructGrid(const unordered_map<int, vector<int>>& adj) {
    unordered_map<int, GridPos> pos;
    unordered_set<int> placed;

    // 1. Find any corner node (degree == 2)
    int start_corner = -1;
    for (const auto& [node, neighbors] : adj) {
        if (neighbors.size() == 2) {
            start_corner = node;
            break;
        }
    }

    // 2. Trace top edge (y = 0) from start_corner to the next corner
    vector<int> prev_row;
    int curr = start_corner;
    int prev = -1;

    while (true) {
        pos[curr] = {(long long)prev_row.size(), 0};
        placed.insert(curr);
        prev_row.push_back(curr);

        if (curr != start_corner && adj.at(curr).size() == 2) {
            break; // Reached the adjacent corner
        }

        int next_node = -1;
        for (int nb : adj.at(curr)) {
            if (nb != prev && adj.at(nb).size() <= 3) {
                next_node = nb;
                break;
            }
        }
        prev = curr;
        curr = next_node;
    }

    // 3. Build subsequent rows downward using the unplaced neighbor of each node in prev_row
    long long y = 1;
    while (placed.size() < adj.size()) {
        vector<int> curr_row;
        for (size_t x = 0; x < prev_row.size(); ++x) {
            int above = prev_row[x];
            int below = -1;
            for (int nb : adj.at(above)) {
                if (!placed.count(nb)) {
                    below = nb;
                    break;
                }
            }
            pos[below] = {(long long)x, y};
            placed.insert(below);
            curr_row.push_back(below);
        }
        prev_row = curr_row;
        ++y;
    }

    return pos;
}

// Transforms a grid coordinate into real coordinates using 3 anchor nodes
GridPos transformPoint(
    GridPos target,
    GridPos g1, GridPos r1,
    GridPos g2, GridPos r2,
    GridPos g3, GridPos r3
) {
    long long dgx2 = g2.x - g1.x, dgy2 = g2.y - g1.y;
    long long dgx3 = g3.x - g1.x, dgy3 = g3.y - g1.y;

    long long drx2 = r2.x - r1.x, dry2 = r2.y - r1.y;
    long long drx3 = r3.x - r1.x, dry3 = r3.y - r1.y;

    long long det = dgx2 * dgy3 - dgy2 * dgx3;

    // Solve [dgx2 dgy2; dgx3 dgy3] * [a; b] = [drx2; drx3]
    long long a = (drx2 * dgy3 - dgy2 * drx3) / det;
    long long b = (dgx2 * drx3 - drx2 * dgx3) / det;

    // Solve [dgx2 dgy2; dgx3 dgy3] * [c; d] = [dry2; dry3]
    long long c = (dry2 * dgy3 - dgy2 * dry3) / det;
    long long d = (dgx2 * dry3 - dry2 * dgx3) / det;

    long long dx = target.x - g1.x;
    long long dy = target.y - g1.y;

    return {
        r1.x + a * dx + b * dy,
        r1.y + c * dx + d * dy
    };
}

int main() {
    vector<vector<char>> data = read("input_AoC_26_q6.txt");
    auto adj = buildAdjacencyList(data);
    auto grid = reconstructGrid(adj);

    // Anchor coordinates given in the problem
    GridPos r1 = {47, 30};
    GridPos r2 = {29, 59};
    GridPos r3 = {56, 35};

    GridPos ans = transformPoint(
        grid[2026],
        grid[1], r1,
        grid[2], r2,
        grid[3], r3
    );

    cout << ans.x << "," << ans.y << endl;

    return 0;
}