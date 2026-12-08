class TrieNode {
public:
    vector<unique_ptr<TrieNode>> children;
    bool word;

    TrieNode() : children(26), word(false) {}
};

class WordDictionary {
private:
    unique_ptr<TrieNode> root;

    bool dfs(const string& word, int i, TrieNode* node) {
        if (!node) return false;

        if (i == word.size()) return node->word;

        char c = word[i];

        if (c == '.') {
            for (auto& child : node->children) {
                if (dfs(word, i + 1, child.get())) {
                    return true;
                }
            }
            return false;
        }

        return dfs(word, i + 1, node->children[c - 'a'].get());
    }

public:
    WordDictionary() : root(make_unique<TrieNode>()) {}

    void addWord(string word) {
        TrieNode* cur = root.get();
        for (char c : word) {
            int idx = c - 'a';
            if (!cur->children[idx]) {
                cur->children[idx] = make_unique<TrieNode>();
            }
            cur = cur->children[idx].get();
        }
        cur->word = true;
    }

    bool search(string word) {
        return dfs(word, 0, root.get());
    }
};