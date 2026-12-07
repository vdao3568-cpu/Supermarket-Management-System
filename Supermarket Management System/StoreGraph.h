#ifndef STORE_GRAPH_H
#define STORE_GRAPH_H

#include <map>
#include <string>
#include <vector>
#include <algorithm>
#include <iostream>
#include <queue>

using namespace std;

/**
 * Name: StoreGraph
 * Class: StoreGraph
 * Data Structure Type: Undirected graph using an adjacency list
 * Purpose: Represents supermarket locations and the paths connecting them.
 * Members: map<string, vector<string>> adjacencyList, addLocation(), connectLocations(), printShortestPath()
 */
class StoreGraph {
private:
    map<string, vector<string>> adjacencyList;

public:
    void addLocation(const string& location) {
        adjacencyList[location];
    }

    void connectLocations(const string& first,
                          const string& second) {
        adjacencyList[first].push_back(second);
        adjacencyList[second].push_back(first);
    }

    void printShortestPath(const string& start,
                           const string& destination) const {
        if (!adjacencyList.count(start) || !adjacencyList.count(destination)) {
            cout << "Location not found.\n";
            return;
        }

        queue<string> locations;
        map<string, string> previous;
        locations.push(start);
        previous[start] = "";

        while (!locations.empty()) {
            string current = locations.front();
            locations.pop();
            if (current == destination) break;

            for (const string& neighbor : adjacencyList.at(current)) {
                if (!previous.count(neighbor)) {
                    previous[neighbor] = current;
                    locations.push(neighbor);
                }
            }
        }

        if (!previous.count(destination)) {
            cout << "No path found.\n";
            return;
        }

        vector<string> path;
        for (string current = destination; !current.empty();
             current = previous[current]) {
            path.push_back(current);
        }
        reverse(path.begin(), path.end());

        for (size_t i = 0; i < path.size(); ++i) {
            if (i > 0) cout << " -> ";
            cout << path[i];
        }
        cout << '\n';
    }
};

#endif
