#include "grid_path.hpp"

std::vector<std::vector<int>> directions = 
    {{0, 1},
    {1, 0},  
    {0, -1}, 
    {-1, 0},
    {-1, -1}, 
    {-1, 1},
    {1, -1}, 
    {1, 1} 
};

bool valid(const Grid &grid, int row, int col) {
    int n = grid.size();
    return (row >= 0 && row < n && col >= 0 && col < n && grid[row][col] == 0);
}

int shortestPathBinaryMatrix(Grid &grid) {
    int n = grid.size();
    if (grid[0][0] == 1 || grid[n-1][n-1] == 1) {
        return -1; // Start or end is blocked
    }

    std::vector<std::vector<bool>> visited(n, std::vector<bool>(n, false));
    std::queue<std::pair<std::pair<int, int>, int>> q; // ((row, col), distance)
    q.push({{0, 0}, 1});
    visited[0][0] = true;

    while (!q.empty()) {
        auto current = q.front();
        q.pop();
        int row = current.first.first;
        int col = current.first.second;
        int dist = current.second;

        if (row == n - 1 && col == n - 1) {
            return dist; // Reached the end
        }

        for (const auto &dir : directions) {
            int newRow = row + dir[0];
            int newCol = col + dir[1];

            if (valid(grid, newRow, newCol) && !visited[newRow][newCol]) {
                visited[newRow][newCol] = true;
                q.push({{newRow, newCol}, dist + 1});
            }
        }
    }

    return -1; // No path found
}