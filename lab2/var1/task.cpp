#include <iostream>
#include <cstddef>
#include <string>
#include <vector>
#include <map>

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
        int current = 0
        int pos = 0;
        while (true) {
            auto it = nodes_[current].children.find(pattern[pos]);

        }
    }
};