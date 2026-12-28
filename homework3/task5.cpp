#include <iostream>
#include <algorithm>
#include <vector>
#include <array>
#include <string>
#include <utility>

class SuffixAutomaton final {
private:
    struct Node {
        std::array<int, 26> next{};
        int suffix_link = -1;
        int max_len = 0;
    };
    std::vector<Node> nodes_;
    int last_ = 0;

    void extend(char c) {
        int index = c - 'a';
        int current = static_cast<int>(nodes_.size());
        nodes_.emplace_back();
        nodes_[current].max_len = nodes_[last_].max_len + 1;
        int p = last_;
        while ((p != -1) && (nodes_[p].next[index] == 0)) {
            nodes_[p].next[index] = current;
            p = nodes_[p].suffix_link;
        }
        if (p == -1) {
            nodes_[current].suffix_link = 0;
        } else {
            int q = nodes_[p].next[index];
            if (nodes_[p].max_len + 1 == nodes_[q].max_len) {
                nodes_[current].suffix_link = q;
            } else {
                int clone = static_cast<int>(nodes_.size());
                nodes_.push_back(nodes_[q]);
                nodes_[clone].max_len = nodes_[p].max_len + 1;
                while ((p != -1) && (nodes_[p].next[index] == q)) {
                    nodes_[p].next[index] = clone;
                    p = nodes_[p].suffix_link;
                }
                nodes_[q].suffix_link = clone;
                nodes_[current].suffix_link = clone;
            }
        }
        last_ = current;
    }

public:
    explicit SuffixAutomaton(const std::string& text) {
        nodes_.reserve(2 * text.size());
        nodes_.emplace_back();
        for (char c : text) {
            extend(c);
        }
    }

    int search(const std::string& text) const {
        int current = 0;
        int length = 0;
        int best = 0;
        for (char c : text) {
            int index = c - 'a';
            while ((current != 0) && (nodes_[current].next[index] == 0)) {
                current = nodes_[current].suffix_link;
                length = nodes_[current].max_len;
            }
            int next = nodes_[current].next[index];
            if (next != 0) {
                current = next;
                ++length;
                best = std::max(best, length);
            } else {
                length = 0;
            }
        }
        return best;
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::string s, t;
    std::cin >> s >> t;
    if (s.size() > t.size()) {
        std::swap(s, t);
    }
    SuffixAutomaton automaton(s);
    std::cout << automaton.search(t) << std::endl;
    return 0;
}