class Solution {
public:
    bool isFresh(int i, int j, vector<vector<int>>& grid) {
        if (i < 0 || i >= grid.size()) return false;
        if (j < 0 || j >= grid[i].size()) return false;
        return grid[i][j] == 1;
    }
    int orangesRotting(vector<vector<int>>& grid) {
        if (grid.empty()) return 0;
        int gridLength = grid[0].size();
        int freshCount = 0;
        queue<int> rottenQ;
        for (int i = 0; i < grid.size(); ++i) {
            for (int j = 0; j < grid[i].size(); ++j) {
                int state = grid[i][j];
                if (state == 1) freshCount++;
                else if (state == 2) {
                    rottenQ.push(i*gridLength + j);
                }
            }
        }
        if (rottenQ.empty()) return freshCount ? -1 : 0;
        set<int> nextRotten;
        int minutes = 0;
        while(rottenQ.empty() == false) {
            // early break if no fresh fruits to rot
            if (freshCount == 0) break;
            int curr = rottenQ.front();
            rottenQ.pop();

            int i = curr / gridLength;
            int j = curr % gridLength;
            if (isFresh(i, j+1, grid))
                nextRotten.insert(i*gridLength + j + 1);
            if (isFresh(i, j-1, grid))
                nextRotten.insert(i*gridLength + j - 1);
            if (isFresh(i+1, j, grid))
                nextRotten.insert((i+1)*gridLength + j);
            if (isFresh(i-1, j, grid))
                nextRotten.insert((i-1)*gridLength + j);

            if (rottenQ.empty()) {
                minutes++;
                for (auto c: nextRotten) {
                    int i = c / gridLength;
                    int j = c % gridLength;
                    grid[i][j] = 2;
                    freshCount--;
                    rottenQ.push(c);
                }
                nextRotten.clear();
            }
        }
        return freshCount ? -1 : minutes;
    }
};
