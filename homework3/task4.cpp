#include <iostream>
#include <unordered_map>
#include <vector>
#include <string>
#include <array>
#include <utility>
#include <queue>

class AhoCorasick final {
private:
    struct Node {
        std::unordered_map<char, int> children;
        int suffix_link = 0;
        int output_link = 0;
        int weight = 0;
        bool terminal = false;
        bool active = false;
    };

    std::vector<Node> nodes_;
    std::vector<int> terminal_order_;

public:
    AhoCorasick() {
        nodes_.reserve(1000001);
        nodes_.emplace_back();
    }

    int addPattern(const std::string& pattern) {
        int current = 0;
        for (char c : pattern) {
            auto it = nodes_[current].children.find(c);
            if (it == nodes_[current].children.end()) {
                nodes_.emplace_back();
                nodes_[current].children[c] = static_cast<int>(nodes_.size()) - 1;
            }
            current = nodes_[current].children[c];
        }
        nodes_[current].terminal = true;
        return current;
    }

private:

    int go(int current, char c) const {
        while (true) {
            auto it = nodes_[current].children.find(c);
            if (it != nodes_[current].children.end()) {
                return it->second;
            }
            if (current == 0) {
                return 0;
            }
            current = nodes_[current].suffix_link;
        }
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
            if (nodes_[v].terminal) {
                terminal_order_.push_back(v);
            }
            for (const auto& [c, u] : nodes_[v].children) {
                int link = go(nodes_[v].suffix_link, c);
                nodes_[u].suffix_link = link;
                if (nodes_[link].terminal) {
                    nodes_[u].output_link = link;
                } else {
                    nodes_[u].output_link = nodes_[link].output_link;
                }
                q.push(u);
            }
        }
    }

    void setActive(int node, bool active) {
        nodes_[node].active = active;
    }

    long long search(const std::string& text) {
        for (int v : terminal_order_) {
            int link = nodes_[v].output_link;
            nodes_[v].weight = static_cast<int>(nodes_[v].active) + nodes_[link].weight;
        }
        long long count = 0;
        int current = 0;
        for (char c : text) {
            current = go(current, c);
            int v = current;
            if (!nodes_[v].terminal) {
                v = nodes_[v].output_link;
            }
            count += nodes_[v].weight;
        }
        return count;
    }

};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int q;
    std::cin >> q;
    std::unordered_map<std::string, int> patterns;
    std::vector<std::array<std::string, 2>> commands;
    std::string first, second;
    AhoCorasick ac;
    for (int i = 0; i < q; ++i) {
        std::cin >> first >> second;
        commands.push_back({first, second});
        if (first == "add") {
            int index = ac.addPattern(second);
            patterns[second] = index;
        }
    }
    ac.build();
    for (const auto& [first, second] : commands) {
        if (first == "add") {
            ac.setActive(patterns[second], true);
        } else if (first == "del") {
            ac.setActive(patterns[second], false);
        } else {
            std::cout << ac.search(second) << std::endl;
        }
    }


    return 0;
}