#include <array>
#include <ios>
#include <iostream>
#include <queue>
#include <ranges>
#include <vector>

constexpr unsigned int n_max = 1e5;

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    unsigned int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<unsigned int>> adj_list(n + 1);
    unsigned int a, b;
    while (m-- > 0) {
        std::cin >> a >> b;
        adj_list[a].push_back(b);
        adj_list[b].push_back(a);
    }
    std::array<unsigned int, n_max + 1> parents {};
    parents[1] = 1;
    std::queue<unsigned int> queue;
    queue.push(1);
    unsigned int computer;
    while (!queue.empty()) {
        computer = queue.front();
        queue.pop();
        for (unsigned int connected_computer : adj_list[computer]) {
            if (parents[connected_computer] == 0) {
                parents[connected_computer] = computer;
                if (connected_computer == n) {
                    break;
                }
                queue.push(connected_computer);
            }
        }
    }
    if (parents[n] == 0) {
        std::cout << "IMPOSSIBLE\n";
    } else {
        unsigned int computer = n;
        std::vector<unsigned int> route { n };
        while (computer != 1) {
            route.push_back(computer = parents[computer]);
        }
        std::cout << route.size() << '\n';
        for (unsigned int route_computer : std::ranges::reverse_view { route }) {
            std::cout << route_computer << ' ';
        }
        std::cout << '\n';
    }
    return 0;
}
