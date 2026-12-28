#include <iostream>
#include <string>
#include <vector>
#include <array>
#include <algorithm>
#include <utility>

class AhoCorasick final {
private:

    struct Node {
        std::array<int, 26> next{};
        int suffix_link = 0;
        int count = 0;
        int first_end = -1;
    };

    std::vector<Node> nodes_;
    std::vector<int> order_;

    static int charIndex(char c) {
        switch (c) {
            case 'a':
                return 0;
            case 'b':
                return 1;
            case 'c':
                return 2;
            case 'd':
                return 3;
            case 'e':
                return 4;
            case 'f':
                return 5;
            case 'g':
                return 6;
            case 'h':
                return 7;
            case 'i':
                return 8;
            case 'j':
                return 9;
            case 'k':
                return 10;
            case 'l':
                return 11;
            case 'm':
                return 12;
            case 'n':
                return 13;
            case 'o':
                return 14;
            case 'p':
                return 15;
            case 'q':
                return 16;
            case 'r':
                return 17;
            case 's':
                return 18;
            case 't':
                return 19;
            case 'u':
                return 20;
            case 'v':
                return 21;
            case 'w':
                return 22;
            case 'x':
                return 23;
            case 'y':
                return 24;
            case 'z':
                return 25;
            default:
                return -1;
        }
    }

public:

    AhoCorasick() {
        nodes_.reserve(500001);
        nodes_.emplace_back();
    }

    void build() {
        for (int k = 0; k < 26; ++k) {
            int u = nodes_[0].next[k];
            if (u != 0) {
                order_.push_back(u);
            }
        }
        for (std::size_t i = 0; i < order_.size(); ++i) {
            int v = order_[i];
            int link = nodes_[v].suffix_link;
            for (int k = 0; k < 26; ++k) {
                int u = nodes_[v].next[k];
                if (u != 0) {
                    nodes_[u].suffix_link = nodes_[link].next[k];
                    order_.push_back(u);
                } else {
                    nodes_[v].next[k] = nodes_[link].next[k];
                }
            }
        }
    }

    int addPattern(const std::string& pattern) {
        int current = 0;
        for (char c : pattern) {
            int index = charIndex(c);
            if (nodes_[current].next[index] == 0) {
                nodes_.emplace_back();
                nodes_[current].next[index] = static_cast<int>(nodes_.size()) - 1;
            }
            current = nodes_[current].next[index];
        }
        return current;
    }

    void search(const std::string& text) {
        int current = 0;
        for (std::size_t i = 0; i < text.size(); ++i) {
            current = nodes_[current].next[charIndex(text[i])];
            ++nodes_[current].count;
            if (nodes_[current].first_end == -1) {
                nodes_[current].first_end = static_cast<int>(i);
            }
        }
    }

    void propagate() {
        for (auto it = order_.rbegin(); it != order_.rend(); ++it) {
            int v = *it;
            int link = nodes_[v].suffix_link;
            nodes_[link].count += nodes_[v].count;
            if (nodes_[v].first_end != -1) {
                if ((nodes_[link].first_end == -1) || (nodes_[link].first_end > nodes_[v].first_end)) {
                    nodes_[link].first_end = nodes_[v].first_end;
                }
            }
        }
    }

    std::pair<int, int> getRes(int node, int length) const {
        if (nodes_[node].count == 0) {
            return {0, -1};
        }
        return {nodes_[node].count, nodes_[node].first_end - length + 1};
    }

};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int z;
    std::cin >> z;
    AhoCorasick trie;
    std::vector<int> terminals;
    std::vector<int> lengths;
    std::string cur_s;
    for (int i = 0; i < z; ++i) {
        std::cin >> cur_s;
        lengths.push_back(cur_s.size());
        terminals.push_back(trie.addPattern(cur_s));
    }
    trie.build();
    std::string text;
    std::cin >> text;
    trie.search(text);
    trie.propagate();
    
    for (int i = 0; i < z; ++i) {
        auto [count, start] = trie.getRes(terminals[i], lengths[i]);
        std::cout << count << std::endl;
    }
    return 0;
}