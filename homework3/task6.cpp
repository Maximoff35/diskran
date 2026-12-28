#include <iostream>
#include <algorithm>
#include <string>
#include <vector>

long long countPalindromes(const std::string& s) {
    int n = static_cast<int>(s.size());
    std::vector<int> odd(n);
    std::vector<int> even(n);
    long long count = 0;
    int left = 0;
    int right = -1;
    for (int i = 0; i < n; ++i) {
        int radius = 1;
        if (i <= right) {
            int mirror = left + right - i;
            radius = std::min(odd[mirror], right - i + 1);
        }
        while ((i - radius >= 0) && (i + radius < n) && (s[i - radius] == s[i + radius])) {
            ++radius;
        }
        odd[i] = radius;
        count += radius;
        if (i + radius - 1 > right) {
            left = i - radius + 1;
            right = i + radius - 1;
        }
    }
    left = 0;
    right = -1;
    for (int i = 0; i < n; ++i) {
        int radius = 0;
        if (i <= right) {
            int mirror = left + right - i + 1;
            radius = std::min(even[mirror], right - i + 1);
        }
        while ((i - radius - 1 >= 0) && (i + radius < n) && (s[i - radius - 1] == s[i + radius])) {
            ++radius;
        }
        even[i] = radius;
        count += radius;
        if (i + radius - 1 > right) {
            left = i - radius;
            right = i + radius - 1;
        }
    }
    return count;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string s;
    std::cin >> s;
    std::cout << countPalindromes(s) << std::endl;
    return 0;
}
