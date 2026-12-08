#include "day06.hpp"

#include <deque>
#include <format>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "util.hpp"

namespace {

// Undirected graph. Nodes are kept in order of first appearance in the input (like the
// Kotlin version's LinkedHashMap), which part 1's tie-breaking and part 2's edge
// identification depend on.
struct Graph {
    std::vector<int> nodes;
    std::unordered_map<int, std::vector<int>> neighbours;

    void add_directed_edge(int from, int to) {
        auto [it, inserted] = neighbours.try_emplace(from);
        if (inserted) nodes.push_back(from);
        it->second.push_back(to);
    }

    const std::vector<int>& neighbours_of(int node) const {
        static const std::vector<int> none;
        const auto it = neighbours.find(node);
        return it == neighbours.end() ? none : it->second;
    }

    std::size_t degree(int node) const { return neighbours_of(node).size(); }
};

Graph parse_graph(std::string_view input) {
    Graph graph;
    for (const auto line : lines(input)) {
        const auto parts = split(line, "-");
        const int source = parse_int<int>(parts.at(0));
        std::vector<int> dests;
        for (const auto& dest : split(parts.at(1), ",")) {
            dests.push_back(parse_int<int>(dest));
        }
        for (const int dest : dests) graph.add_directed_edge(source, dest);
        for (const int dest : dests) graph.add_directed_edge(dest, source);
    }
    return graph;
}

// Multi-source breadth-first search: distance from the nearest source to every node
// (-1 for unreachable).
std::unordered_map<int, int> bfs(const Graph& graph, const std::vector<int>& sources) {
    std::unordered_map<int, int> distances;
    for (const int node : graph.nodes) distances[node] = -1;
    for (const int source : sources) distances[source] = 0;

    std::deque<int> queue(sources.begin(), sources.end());
    while (!queue.empty()) {
        const int u = queue.front();
        queue.pop_front();
        for (const int v : graph.neighbours_of(u)) {
            if (distances[v] == -1) {
                distances[v] = distances[u] + 1;
                queue.push_back(v);
            }
        }
    }
    return distances;
}

std::vector<int> nodes_with_degree(const Graph& graph, std::size_t degree) {
    std::vector<int> result;
    for (const int node : graph.nodes) {
        if (graph.degree(node) == degree) result.push_back(node);
    }
    return result;
}

// Connected components of the subgraph induced by the given nodes, in order of each
// component's first node.
std::vector<std::vector<int>> connected_components(const Graph& graph, const std::vector<int>& nodes) {
    const std::unordered_set<int> in_subgraph(nodes.begin(), nodes.end());
    std::unordered_set<int> visited;
    std::vector<std::vector<int>> components;

    for (const int start : nodes) {
        if (!visited.insert(start).second) continue;

        auto& component = components.emplace_back();
        std::deque<int> queue{start};
        while (!queue.empty()) {
            const int node = queue.front();
            queue.pop_front();
            component.push_back(node);
            for (const int neighbour : graph.neighbours_of(node)) {
                if (in_subgraph.contains(neighbour) && visited.insert(neighbour).second) {
                    queue.push_back(neighbour);
                }
            }
        }
    }
    return components;
}

} // namespace

// The node furthest from all of the grid's corners (the nodes with only two neighbours).
int day06_part1(std::string_view input) {
    const auto graph = parse_graph(input);
    const auto distances = bfs(graph, nodes_with_degree(graph, 2));

    // Last node with the greatest distance, matching Kotlin's sortedBy { }.last().
    int furthest = graph.nodes.front();
    for (const int node : graph.nodes) {
        if (distances.at(node) >= distances.at(furthest)) furthest = node;
    }
    return furthest;
}

// Coordinates of node 2026, found from its distance to the left and top edges of the grid.
std::string day06_part2(std::string_view input) {
    const auto graph = parse_graph(input);

    // Non-corner nodes on the edge of the grid have three neighbours. The edges are the
    // connected components of those nodes.
    const auto components = connected_components(graph, nodes_with_degree(graph, 3));

    // Specific to my input: components[0] is the left (x0) edge and components[1] the
    // top (y0) edge, and these are the grid's coordinate offsets.
    constexpr int x0 = 20;
    constexpr int y0 = 26;
    const auto& left_edge = components.at(0);
    const auto& top_edge = components.at(1);

    const int x = bfs(graph, left_edge).at(2026) + x0;
    const int y = bfs(graph, top_edge).at(2026) + y0;
    return std::format("{},{}", x, y);
}
