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

    struct Node {
        int start;
        int end;
        int suffix_index = -1;
        std::map<char, int> children;
    };

    std::vector<Node> nodes_;

    int addNode(int start, int end, int suffix_index = -1) {
        Node node{start, end, suffix_index, {}};
        nodes_.push_back(node);
        return static_cast<int>(nodes_.size()) - 1;
    }

    void insertSuffix(int suffix_index) {
        int current = 0;
        int pos = suffix_index;
        while (true) {
            auto it = nodes_[current].children.find(text_[pos]);
            if (it == nodes_[current].children.end()) {
                int new_node = addNode(pos, text_.size(), suffix_index);
                nodes_[current].children.emplace(text_[pos], new_node);
                return;
            }
            int next = it->second;
            int start = nodes_[next].start;
            int end = nodes_[next].end;
            int matched = 0;
            while ((start + matched < end) && (pos + matched < text_.size()) && (text_[start + matched] == text_[pos + matched])) {
                ++matched;
            }
            if (matched == end - start) {
                current = next;
                pos += matched;
                continue;
            }
            int split = addNode(start, start + matched);
            nodes_[current].children.at(text_[pos]) = split;
            nodes_[next].start += matched;
            nodes_[split].children.emplace(text_[start + matched], next);
            int new_node = addNode(pos + matched, text_.size(), suffix_index);
            nodes_[split].children.emplace(text_[pos + matched], new_node);
            return;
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
            insertSuffix(i);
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
            int end = nodes_[next].end;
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