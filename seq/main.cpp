#include <cerrno>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <fstream>
#include <queue>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>

typedef int node_id;
typedef std::unordered_map<node_id, std::unordered_set<node_id>> adjacency_list;

int main(void) {
    std::ifstream dataset("./datasets/ca-grqc/ca-GrQc.txt");          

    if (!dataset) {
        std::cerr << "Could not open file: " << std::strerror(errno);
        return 1;
    }

    std::string line;

    adjacency_list graph;

    while (std::getline(dataset, line)) {
        if (line.size() > 0 && line.front() != '#') {
            std::stringstream line_ss(line);
            std::string line_part;

            std::getline(line_ss, line_part, '\t');
            node_id r_node_id = std::atoi(line_part.data());

            std::getline(line_ss, line_part, '\t');
            node_id l_node_id = std::atoi(line_part.data());

            graph.try_emplace(r_node_id, std::unordered_set<node_id>());
            graph.try_emplace(l_node_id, std::unordered_set<node_id>());
            graph[r_node_id].insert(l_node_id);
            graph[l_node_id].insert(r_node_id);
        }
    }

    dataset.close();

    std::queue<std::pair<node_id, int>> bfs_queue;
    std::unordered_set<node_id> visited;
    std::unordered_map<node_id, int> distance_map;

    std::cout << "choose starting node: ";

    node_id starting_node;
    std::cin >> starting_node;

    while (!graph.contains(starting_node)) {
        std::cout << "this node does not exist" << std::endl;
        std::cout << "choose starting node: ";
        std::cin >> starting_node;
    }

    bfs_queue.push(std::make_pair(starting_node, 0));
    visited.insert(starting_node);
    distance_map.try_emplace(starting_node, 0);

    while (!bfs_queue.empty()) {
        auto [next, distance] = bfs_queue.front();
        bfs_queue.pop();

        for (const auto& neighbor : graph.at(next)) {
            if (!visited.contains(neighbor)) {
                bfs_queue.push(std::make_pair(neighbor, distance + 1));
                distance_map.try_emplace(neighbor, distance + 1);
                visited.insert(neighbor);
            }
        }
    }

    for (const auto& node_neighbor_pair : graph) {
        std::cout << starting_node << " -> " << node_neighbor_pair.first << ": ";
        auto it = distance_map.find(node_neighbor_pair.first);
        if (it != distance_map.end()) {
            std::cout << it->second;
        } else {
            std::cout << -1;
        }

        std::cout << std::endl;
    }
     
    return 0;
}
