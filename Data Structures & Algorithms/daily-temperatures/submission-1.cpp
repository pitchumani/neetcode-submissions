class Solution {
public:
    vector<int> dailyTemperatures(vector<int>& temperatures) {
        vector<int> result(temperatures.size(), 0);
        stack<int> pending;
        for (int i = 0; i < temperatures.size(); ++i) {
            while (!pending.empty() && temperatures[i] > temperatures[pending.top()]) {
                int j = pending.top();
                pending.pop();
                result[j] = i - j;
            }
            pending.push(i);
        }
        return result;
    }
};
