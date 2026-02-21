#include <bits/stdc++.h>

using namespace std;

struct Suggestion
{
    string word;
    int freq;

    bool operator>(const Suggestion &other) const
    {
        if (freq != other.freq)
            return freq > other.freq;
        return word < other.word;
    }
};

class TrieNode
{
public:
    unordered_map<char, TrieNode *> children;
    vector<Suggestion> top5;

    void update(const string &word, int freq)
    {
        bool exists = false;
        for (auto &s : top5)
        {
            if (s.word == word)
            {
                s.freq = freq;
                exists = true;
                break;
            }
        }
        if (!exists)
            top5.push_back({word, freq});
        sort(top5.begin(), top5.end(), greater<Suggestion>());
        if (top5.size() > 5)
            top5.pop_back();
    }
};

class AutocompleteSystem
{
private:
    TrieNode *root;

public:
    AutocompleteSystem() { root = new TrieNode(); }

    void insert(string word, int freq)
    {
        TrieNode *curr = root;
        for (char c : word)
        {
            if (!curr->children.count(c))
                curr->children[c] = new TrieNode();
            curr = curr->children[c];
            curr->update(word, freq);
        }
    }

    vector<string> search(string prefix)
    {
        TrieNode *curr = root;
        for (char c : prefix)
        {
            if (!curr->children.count(c))
                return {};
            curr = curr->children[c];
        }
        vector<string> res;
        for (const auto &s : curr->top5)
        {
            res.push_back(s.word);
        }
        return res;
    }
};

int main()
{
    AutocompleteSystem sys;

    sys.insert("apple", 50);
    sys.insert("apply", 60);
    sys.insert("app", 100);
    sys.insert("aptitude", 30);
    sys.insert("applepie", 45);
    sys.insert("application", 75);

    vector<string> results = sys.search("app");
    for (const string &s : results)
    {
        cout << s << endl;
    }

    return 0;
}