class Solution {
public:
    void dfs(vector<vector<int>>& grid, int i, int j, int& area) {
        if (i < 0 || i >= grid.size()) return;
        if (j < 0 || j >= grid[i].size()) return;

        if (grid[i][j] == 0) return;
        area++;
        grid[i][j] = 0;
        dfs(grid, i, j+1, area);
        dfs(grid, i, j-1, area);
        dfs(grid, i+1, j, area);
        dfs(grid, i-1, j, area);
    }

    int maxAreaOfIsland(vector<vector<int>>& grid) {
        int maxArea = 0;
        for (int i = 0; i < grid.size(); ++i) {
            for (int j = 0; j < grid[i].size(); ++j) {
                if (grid[i][j] == 1) {
                    int area = 0;
                    dfs(grid, i, j, area);
                    maxArea = std::max(area, maxArea);
                }
            }
        }
        return maxArea;
    }
};
