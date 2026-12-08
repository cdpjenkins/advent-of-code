#include "day06.hpp"

#include <algorithm>
#include <cctype>
#include <format>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

#include "util.hpp"

// Node numbers are small (up to a few thousand), so everything here is stored in plain arrays
// indexed by node number, rather than in hash maps. That keeps memory allocations to a handful,
// which matters on the Atari, where each malloc and free is slow.

namespace {

// Undirected graph. Nodes are kept in order of first appearance in the input (like the
// Kotlin version's LinkedHashMap), which part 1's tie-breaking and part 2's edge
// identification depend on.
class Graph {
public:
    explicit Graph(std::string_view input) {
        const auto edges = parse_edges(input);

        // Neighbours are stored together, node after node, with where each node's start.
        int max_node = 0;
        for (const auto& [a, b] : edges) max_node = std::max({max_node, a, b});
        first_neighbour_.assign(max_node + 2, 0);
        for (const auto& [a, b] : edges) {
            ++first_neighbour_[a + 1];
            ++first_neighbour_[b + 1];
        }
        for (int node = 0; node <= max_node; ++node) first_neighbour_[node + 1] += first_neighbour_[node];

        neighbours_.resize(first_neighbour_.back());
        std::vector<int> next = first_neighbour_;
        for (const auto& [a, b] : edges) {
            neighbours_[next[a]++] = b;
            neighbours_[next[b]++] = a;
        }
    }

    // Every node, in order of first appearance.
    const std::vector<int>& nodes() const { return nodes_; }

    // One past the highest node number.
    int end() const { return static_cast<int>(first_neighbour_.size()) - 1; }

    bool contains(int node) const { return 0 <= node && node < end() && degree(node) > 0; }

    std::span<const int> neighbours(int node) const {
        return std::span{neighbours_}.subspan(first_neighbour_[node], degree(node));
    }

    int degree(int node) const { return first_neighbour_[node + 1] - first_neighbour_[node]; }

private:
    // Lines like "5-7,6,2": an edge from the first node to each of the others.
    std::vector<std::pair<int, int>> parse_edges(std::string_view input) {
        std::vector<std::pair<int, int>> edges;
        std::vector<char> seen;
        auto note = [&](int node) {
            if (node >= static_cast<int>(seen.size())) seen.resize(node + 1);
            if (!seen[node]) {
                seen[node] = 1;
                nodes_.push_back(node);
            }
        };

        for (const auto line : lines(input)) {
            std::size_t pos = 0;
            const int source = read_node(line, pos);
            expect(line, pos, '-');
            note(source);
            std::size_t first_edge = edges.size();
            do {
                edges.emplace_back(source, read_node(line, pos));
            } while (pos < line.size() && line[pos++] == ',');
            if (pos != line.size()) throw std::invalid_argument("Invalid line: " + std::string{line});
            for (std::size_t i = first_edge; i < edges.size(); ++i) note(edges[i].second);
        }
        return edges;
    }

    static int read_node(std::string_view line, std::size_t& pos) {
        const std::size_t start = pos;
        while (pos < line.size() && std::isdigit(static_cast<unsigned char>(line[pos]))) ++pos;
        return parse_int<int>(line.substr(start, pos - start));
    }

    static void expect(std::string_view line, std::size_t& pos, char c) {
        if (pos >= line.size() || line[pos] != c) throw std::invalid_argument("Invalid line: " + std::string{line});
        ++pos;
    }

    std::vector<int> nodes_;
    std::vector<int> first_neighbour_;
    std::vector<int> neighbours_;
};

// Multi-source breadth-first search: distance from the nearest source to every node, indexed
// by node number (-1 for unreachable).
std::vector<int> bfs(const Graph& graph, std::span<const int> sources) {
    std::vector<int> distances(graph.end(), -1);
    std::vector<int> queue;
    queue.reserve(graph.nodes().size());
    for (const int source : sources) {
        distances[source] = 0;
        queue.push_back(source);
    }

    for (std::size_t head = 0; head < queue.size(); ++head) {
        const int u = queue[head];
        for (const int v : graph.neighbours(u)) {
            if (distances[v] == -1) {
                distances[v] = distances[u] + 1;
                queue.push_back(v);
            }
        }
    }
    return distances;
}

std::vector<int> nodes_with_degree(const Graph& graph, int degree) {
    std::vector<int> result;
    for (const int node : graph.nodes()) {
        if (graph.degree(node) == degree) result.push_back(node);
    }
    return result;
}

// Connected components of the subgraph induced by the given nodes, in order of each
// component's first node.
std::vector<std::vector<int>> connected_components(const Graph& graph, const std::vector<int>& nodes) {
    std::vector<char> in_subgraph(graph.end());
    for (const int node : nodes) in_subgraph[node] = 1;
    std::vector<char> visited(graph.end());
    std::vector<std::vector<int>> components;

    for (const int start : nodes) {
        if (visited[start]) continue;
        visited[start] = 1;

        // The component doubles as the breadth-first search's queue.
        auto& component = components.emplace_back();
        component.push_back(start);
        for (std::size_t head = 0; head < component.size(); ++head) {
            for (const int neighbour : graph.neighbours(component[head])) {
                if (in_subgraph[neighbour] && !visited[neighbour]) {
                    visited[neighbour] = 1;
                    component.push_back(neighbour);
                }
            }
        }
    }
    return components;
}

int distance_to(const Graph& graph, std::span<const int> sources, int node) {
    if (!graph.contains(node)) throw std::out_of_range(std::format("No node {}", node));
    return bfs(graph, sources)[node];
}

} // namespace

// The node furthest from all of the grid's corners (the nodes with only two neighbours).
int day06_part1(std::string_view input) {
    const Graph graph{input};
    if (graph.nodes().empty()) throw std::invalid_argument("Empty graph");
    const auto distances = bfs(graph, nodes_with_degree(graph, 2));

    // Last node with the greatest distance, matching Kotlin's sortedBy { }.last().
    int furthest = graph.nodes().front();
    for (const int node : graph.nodes()) {
        if (distances[node] >= distances[furthest]) furthest = node;
    }
    return furthest;
}

// Coordinates of node 2026, found from its distance to the left and top edges of the grid.
std::string day06_part2(std::string_view input) {
    const Graph graph{input};

    // Non-corner nodes on the edge of the grid have three neighbours. The edges are the
    // connected components of those nodes.
    const auto components = connected_components(graph, nodes_with_degree(graph, 3));

    // Specific to my input: components[0] is the left (x0) edge and components[1] the
    // top (y0) edge, and these are the grid's coordinate offsets.
    constexpr int x0 = 20;
    constexpr int y0 = 26;
    const auto& left_edge = components.at(0);
    const auto& top_edge = components.at(1);

    const int x = distance_to(graph, left_edge, 2026) + x0;
    const int y = distance_to(graph, top_edge, 2026) + y0;
    return std::format("{},{}", x, y);
}
