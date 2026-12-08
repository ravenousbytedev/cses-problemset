#include <algorithm>
#include <array>
#include <bitset>
#include <ios>
#include <iostream>
#include <queue>
#include <ranges>
#include <string>
#include <vector>

constexpr unsigned int nm_max = 1000;

struct Point {
    unsigned int i, j;
    bool operator==(const Point &other) const {
        return i == other.i && j == other.j;
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    unsigned int n, m;
    std::cin >> n >> m >> std::ws;
    Point a, b;
    std::array<std::bitset<nm_max>, nm_max> labyrinth;
    for (unsigned int i = 0; i < n; ++i) {
        for (unsigned int j = 0; j < m; ++j) {
            switch (std::cin.get()) {
            case 'A':
                a = { .i = i, .j = j };
                break;
            case 'B':
                b = { .i = i, .j = j };
                break;
            case '#':
                labyrinth[i][j] = true;
            }
        }
        std::cin.get();
    }
    std::vector<std::array<char, nm_max>> directions(n);
    directions[a.i][a.j] = ' ';
    std::queue<Point> queue;
    queue.push(a);
    const auto visit = [&](char direction, const Point &pt) -> bool {
        if (
            pt.i >= n ||
            pt.j >= m ||
            labyrinth[pt.i][pt.j] ||
            directions[pt.i][pt.j] != '\0'
        ) {
            return false;
        }
        directions[pt.i][pt.j] = direction;
        if (pt == b) {
            return true;
        }
        queue.push(pt);
        return false;
    };
    while (!queue.empty()) {
        if (
            visit(
                'U',
                { queue.front().i - 1, queue.front().j }
            ) ||
            visit(
                'D',
                { queue.front().i + 1, queue.front().j }
            ) ||
            visit(
                'L',
                { queue.front().i, queue.front().j - 1 }
            ) ||
            visit(
                'R',
                { queue.front().i, queue.front().j + 1 }
            )
        ) {
            break;
        }
        queue.pop();
    }
    if (directions[b.i][b.j] == '\0') {
        std::cout << "NO\n";
    } else {
        std::cout << "YES\n";
        std::string path;
        while (b != a) {
            path += directions[b.i][b.j];
            switch (directions[b.i][b.j]) {
            case 'U':
                ++b.i;
                break;
            case 'D':
                --b.i;
                break;
            case 'L':
                ++b.j;
                break;
            case 'R':
                --b.j;
            }
        }
        std::ranges::reverse(path);
        std::cout << path.length() << '\n' << path << '\n';
    }
    return 0;
}
