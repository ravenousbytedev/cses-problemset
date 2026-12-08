#include <array>
#include <ios>
#include <iostream>
#include <vector>

constexpr unsigned int n_max = 2e5;

void solve(
    std::vector<std::vector<unsigned int>> &adj_list,
    std::array<unsigned int, n_max + 1> &subordinate_counts,
    unsigned int employee
) {
    subordinate_counts[employee] = 0;
    for (unsigned int direct_subordinate : adj_list[employee]) {
        solve(adj_list, subordinate_counts, direct_subordinate);
        subordinate_counts[employee] += subordinate_counts[direct_subordinate] + 1;
    }
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    unsigned int n;
    std::cin >> n;
    std::vector<std::vector<unsigned int>> adj_list(n + 1);
    unsigned int boss;
    for (unsigned int i = 2; i <= n; ++i) {
        std::cin >> boss;
        adj_list[boss].push_back(i);
    }
    std::array<unsigned int, n_max + 1> subordinate_counts;
    solve(adj_list, subordinate_counts, 1);
    for (unsigned int i = 1; i <= n; ++i) {
        std::cout << subordinate_counts[i] << ' ';
    }
    std::cout << '\n';
    return 0;
}
