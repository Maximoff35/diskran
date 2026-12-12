#include <iostream>
#include <cstddef>
#include <string>
#include <vector>
#include <map>
#include <stack>
#include <algorithm>

class SuffixTree {
private:
    std::string text_;
    int leaf_end_ = 0;
    int active_node_ = 0;
    int active_edge_ = 0;
    int active_length_ = 0;
    int remainder_ = 0;

    struct Node {
        int start;
        int end;
        int suffix_index = -1;
        std::map<char, int> children;
        int suffix_link = 0;
    };

    std::vector<Node> nodes_;

    int addNode(int start, int end, int suffix_index = -1) {
        Node node{start, end, suffix_index, {}};
        nodes_.push_back(node);
        return static_cast<int>(nodes_.size()) - 1;
    }

    int edgeEnd(int node) const {
        return nodes_[node].end == -1 ? leaf_end_ : nodes_[node].end;
    }

    int edgeLength(int node) const {
        return edgeEnd(node) - nodes_[node].start;
    }

    bool walkDown(int next) {
        int length = edgeLength(next);
        if (active_length_ < length) {
            return false;
        }
        active_edge_ += length;
        active_length_ -= length;
        active_node_ = next;
        return true;
    }

    void extend(int pos) {
        leaf_end_ = pos + 1;
        ++remainder_;
        int last_new_node = -1;
        while (remainder_ > 0) {
            if (active_length_ == 0) {
                active_edge_ = pos;
            }
            auto it = nodes_[active_node_].children.find(text_[active_edge_]);
            if (it == nodes_[active_node_].children.end()) {
                int new_node = addNode(pos, -1, pos - remainder_ + 1);
                nodes_[active_node_].children.emplace(text_[active_edge_], new_node);
                if (last_new_node != -1) {
                    nodes_[last_new_node].suffix_link = active_node_;
                    last_new_node = -1;
                }
            } else {
                int next = it->second;
                if (walkDown(next)) {
                    continue;
                }
                if (text_[nodes_[next].start + active_length_] == text_[pos]) {
                    if (last_new_node != -1) {
                        nodes_[last_new_node].suffix_link = active_node_;
                        last_new_node = -1;
                    }
                    ++active_length_;
                    break;
                }
                int start = nodes_[next].start;
                int split = addNode(start, start + active_length_);
                nodes_[active_node_].children.at(text_[active_edge_]) = split;
                nodes_[next].start += active_length_;
                nodes_[split].children.emplace(text_[nodes_[next].start], next);
                int new_node = addNode(pos, -1, pos - remainder_ + 1);
                nodes_[split].children.emplace(text_[pos], new_node);
                if (last_new_node != -1) {
                    nodes_[last_new_node].suffix_link = split;
                }
                last_new_node = split;
            }
            --remainder_;
            if ((active_node_ == 0) && (active_length_ > 0)) {
                --active_length_;
                active_edge_ = pos - remainder_ + 1;
            } else if (active_node_ != 0) {
                active_node_ = nodes_[active_node_].suffix_link;
            }
        }
    }

    void collectLeaves(int current, std::vector<int>& res) const {
        std::stack<int> st;
        st.push(current);
        while (!st.empty()) {
            int cur = st.top();
            st.pop();
            if (nodes_[cur].suffix_index != -1) {
                res.push_back(nodes_[cur].suffix_index);
            }
            for (const auto& [ch, next] : nodes_[cur].children) {
                st.push(next);
            }
        }
    }

public:
    explicit SuffixTree(const std::string& text)
        : text_(text) {
        text_ += '\0';
        addNode(-1, -1);
        for (std::size_t i = 0; i < text_.size(); ++i) {
            extend(i);
        }
    }

    std::vector<int> search(const std::string& pattern) const {
        if (pattern.empty()) {
            return {};
        }
        int current = 0;
        int pos = 0;
        while (pos < pattern.size()) {
            auto it = nodes_[current].children.find(pattern[pos]);
            if (it == nodes_[current].children.end()) {
                return {};
            }
            int next = it->second;
            int start = nodes_[next].start;
            int end = edgeEnd(next);
            int matched = 0;
            while ((start + matched < end) && (pos + matched < pattern.size()) && (text_[start + matched] == pattern[pos + matched])) {
                ++matched;
            }
            pos += matched;
            if ((pos < pattern.size()) && (start + matched < end)) {
                return {};
            }
            current = next;
        }
        std::vector<int> res;
        collectLeaves(current, res);
        return res;
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string text;
    if (!std::getline(std::cin, text)) {
        return 0;
    }
    SuffixTree tree{text};
    std::string pattern;
    int number = 0;
    while (std::getline(std::cin, pattern)) {
        ++number;
        std::vector<int> res = tree.search(pattern);
        if (res.empty()) {
            continue;
        }
        std::sort(res.begin(), res.end());
        std::cout << number << ": " << res[0] + 1;
        for (std::size_t i = 1; i < res.size(); ++i) {
            std::cout << ", " << res[i] + 1;
        }
        std::cout << '\n';
    }

    return 0;
}