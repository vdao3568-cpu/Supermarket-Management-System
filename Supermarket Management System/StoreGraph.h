#ifndef STORE_GRAPH_H
#define STORE_GRAPH_H

#include <map>
#include <string>
#include <vector>
#include <algorithm>
#include <iostream>
#include <queue>

class StoreGraph {
private:
    std::map<std::string, std::vector<std::string>> adjacencyList;

public:
    void addLocation(const std::string& location) {
        adjacencyList[location];
    }

    void connectLocations(const std::string& first,
                          const std::string& second) {
        addLocation(first);
        addLocation(second);
        adjacencyList[first].push_back(second);
        adjacencyList[second].push_back(first);
    }

    void displayMap() const {
        for (const auto& location : adjacencyList) {
            std::cout << location.first << " connects to: ";
            if (location.second.empty()) {
                std::cout << "no other locations";
            } else {
                for (size_t i = 0; i < location.second.size(); ++i) {
                    if (i > 0) std::cout << ", ";
                    std::cout << location.second[i];
                }
            }
            std::cout << '\n';
        }
    }

    bool hasPath(const std::string& start,
                 const std::string& destination) const {
        if (!adjacencyList.count(start) || !adjacencyList.count(destination))
            return false;

        std::queue<std::string> locations;
        std::map<std::string, bool> visited;
        locations.push(start);
        visited[start] = true;

        while (!locations.empty()) {
            std::string current = locations.front();
            locations.pop();
            if (current == destination) return true;

            for (const std::string& neighbor : adjacencyList.at(current)) {
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    locations.push(neighbor);
                }
            }
        }
        return false;
    }

    void printShortestPath(const std::string& start,
                           const std::string& destination) const {
        if (!adjacencyList.count(start) || !adjacencyList.count(destination)) {
            std::cout << "Location not found.\n";
            return;
        }

        std::queue<std::string> locations;
        std::map<std::string, std::string> previous;
        locations.push(start);
        previous[start] = "";

        while (!locations.empty()) {
            std::string current = locations.front();
            locations.pop();
            if (current == destination) break;

            for (const std::string& neighbor : adjacencyList.at(current)) {
                if (!previous.count(neighbor)) {
                    previous[neighbor] = current;
                    locations.push(neighbor);
                }
            }
        }

        if (!previous.count(destination)) {
            std::cout << "No path found.\n";
            return;
        }

        std::vector<std::string> path;
        for (std::string current = destination; !current.empty();
             current = previous[current]) {
            path.push_back(current);
        }
        std::reverse(path.begin(), path.end());

        for (size_t i = 0; i < path.size(); ++i) {
            if (i > 0) std::cout << " -> ";
            std::cout << path[i];
        }
        std::cout << '\n';
    }
};

#endif
