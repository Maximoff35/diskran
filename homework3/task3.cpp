#include <iostream>
#include <map>
#include <vector>
#include <string>
#include <utility>
#include <queue>

class AhoCorasick final {
private:
    struct Node {
        std::map<char, int> children;
        int suffix_link = 0;
        int output_link = 0;
        std::vector<int> offsets;
    };

    std::vector<Node> nodes_;
    int mask_length_ = 0;
    int pieces_count_ = 0;

public:
    AhoCorasick() {
        nodes_.emplace_back();
    }

    void addPattern(const std::string& pattern, int offset) {
        int current = 0;
        for (char c : pattern) {
            auto it = nodes_[current].children.find(c);
            if (it == nodes_[current].children.end()) {
                nodes_.emplace_back();
                nodes_[current].children[c] = static_cast<int>(nodes_.size()) - 1;
            }
            current = nodes_[current].children[c];
        }
        nodes_[current].offsets.push_back(offset);
        ++pieces_count_;
    }

    void addMask(const std::string& mask) {
        mask_length_ = static_cast<int>(mask.size());
        std::string piece;
        for (int i = 0; i < mask_length_; ++i) {
            if (mask[i] != '?') {
                piece += mask[i];
            } else {
                if (!piece.empty()) {
                    addPattern(piece, i - 1);
                    piece = "";
                }
            }
        }
        if (!piece.empty()) {
            addPattern(piece, mask_length_ - 1);
        }
    }

private:

    int go(int current, char c) const {
        while ((current != 0) && (nodes_[current].children.find(c) == nodes_[current].children.end())) {
            current = nodes_[current].suffix_link;
        }
        auto it = nodes_[current].children.find(c);
        if (it != nodes_[current].children.end()) {
            return it->second;
        }
        return 0;
    }

public:

    void build() {
        std::queue<int> q;
        for (const auto& [c, u] : nodes_[0].children) {
            q.push(u);
        }
        while (!q.empty()) {
            int v = q.front();
            q.pop();
            for (const auto& [c, u] : nodes_[v].children) {
                nodes_[u].suffix_link = go(nodes_[v].suffix_link, c);
                int link = nodes_[u].suffix_link;
                if (nodes_[link].offsets.empty()) {
                    nodes_[u].output_link = nodes_[link].output_link;
                } else {
                    nodes_[u].output_link = link;
                }

                q.push(u);
            }
        }
    }

    std::pair<int, int> search(const std::string& text) const {
        int n = static_cast<int>(text.size());
        if (mask_length_ > n) {
            return {0, -1};
        }
        int positions = n - mask_length_ + 1;
        std::vector<int> hits(positions, 0);
        int current = 0;
        for (int i = 0; i < n; ++i) {
            current = go(current, text[i]);
            int v = current;
            while (v != 0) {
                for (int offset : nodes_[v].offsets) {
                    int start = i - offset;
                    if ((start >= 0) && (start < positions)) {
                        ++hits[start];
                    }
                }
                v = nodes_[v].output_link;
            }
        }
        int count = 0;
        int first = -1;
        for (int i = 0; i < positions; ++i) {
            if (hits[i] == pieces_count_) {
                ++count;
                if (first == -1) {
                    first = i;
                }
            }
        }
        return {count, first};
    }

};


int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string mask, text;
    std::cin >> mask >> text;

    AhoCorasick ac;
    ac.addMask(mask);
    ac.build();

    auto [count, first] = ac.search(text);
    std::cout << count << ' ' << first << std::endl;

    return 0;
}