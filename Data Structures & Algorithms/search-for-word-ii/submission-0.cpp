class Solution {
    struct Trie {
        Trie* children[26];
        bool endOfWord;
        int index;
        Trie() {
            for (int i = 0; i < 26; ++i) {
                children[i] = nullptr;
            }
            endOfWord = false;
            index = -1;
        }
    };
public:
    Trie* root;
    Solution() {
        root = new Trie();
    }
    void addWord(string& word, int idx) {
        auto p = root;
        for (auto c: word) {
            if (!p->children[c-'a'])
            p->children[c-'a'] = new Trie();
            p = p->children[c-'a'];
        }
        p->endOfWord = true;
        p->index = idx;
    }
    void dfs(vector<vector<char>>& board, int i, int j, Trie* node, vector<string>& words, vector<string>& foundWords) {
        if (i < 0 || i >= board.size()) return;
        if (j < 0 || j >= board[i].size()) return;

        char c = board[i][j];
        if (c == '#' || !node->children[c-'a']) return;

        node = node->children[c-'a'];
        if (node->endOfWord) {
            foundWords.push_back(words[node->index]);
            node->endOfWord = false;
        }

        board[i][j] = '#';
        dfs(board, i + 1, j, node, words, foundWords);
        dfs(board, i - 1, j, node, words, foundWords);
        dfs(board, i, j+1, node, words, foundWords);
        dfs(board, i, j-1, node, words, foundWords);
        board[i][j] = c;
    }

    vector<string> findWords(vector<vector<char>>& board, vector<string>& words) {
        int idx = 0;
        for (auto &word: words) { addWord(word, idx++);}
        vector<string> foundWords;
        for (int i = 0; i < board.size(); ++i) {
            for (int j = 0; j < board[i].size(); ++j) {
                dfs(board, i, j, root, words, foundWords);
            }
        }
        return foundWords;
    }
};
