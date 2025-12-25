#include <iostream>
#include <unordered_map>
#include <vector>
#include <queue>
#include <stack>
#include <string>
#include <limits>
#include <algorithm>
#include <windows.h>

using namespace std;

unordered_map<string, vector<pair<string, int>>> campus_graph;
vector<string> all_locations;

void animated_print(string text) {
    for (int i = 0; i < text.length(); i++) {
        cout << text[i];
        cout.flush();
        Sleep(30);
    }
}

void animated_print_line(string text) {
    animated_print(text);
    cout << endl;
}

void initialize_graph() {
    all_locations = {
        "Main Entrance",
        "Central Road",
        "Admin Junction",
        "Academic Junction",
        "AUSOM Admin Block",
        "Mosque",
        "A Block",
        "B Block",
        "C Block",
        "Library",
        "Aviation & Aerospace Block",
        "Cafeteria Junction",
        "Cafe",
        "Ground Cafeteria",
        "Car Parking",
        "Sports Complex",
        "FMC Parking",
        "FMC Building"
    };

    campus_graph["Main Entrance"].push_back({ "Central Road", 120 });

    campus_graph["Central Road"].push_back({ "Main Entrance", 120 });
    campus_graph["Central Road"].push_back({ "Admin Junction", 90 });
    campus_graph["Central Road"].push_back({ "Academic Junction", 140 });
    campus_graph["Central Road"].push_back({ "Car Parking", 100 });

    campus_graph["Admin Junction"].push_back({ "Central Road", 90 });
    campus_graph["Admin Junction"].push_back({ "AUSOM Admin Block", 50 });
    campus_graph["Admin Junction"].push_back({ "Mosque", 70 });

    campus_graph["Academic Junction"].push_back({ "Central Road", 140 });
    campus_graph["Academic Junction"].push_back({ "A Block", 60 });
    campus_graph["Academic Junction"].push_back({ "B Block", 70 });
    campus_graph["Academic Junction"].push_back({ "C Block", 80 });
    campus_graph["Academic Junction"].push_back({ "Library", 90 });
    campus_graph["Academic Junction"].push_back({ "Aviation & Aerospace Block", 110 });

    campus_graph["AUSOM Admin Block"].push_back({ "Admin Junction", 50 });

    campus_graph["Mosque"].push_back({ "Admin Junction", 70 });

    campus_graph["A Block"].push_back({ "Academic Junction", 60 });

    campus_graph["B Block"].push_back({ "Academic Junction", 70 });

    campus_graph["C Block"].push_back({ "Academic Junction", 80 });

    campus_graph["Library"].push_back({ "Academic Junction", 90 });
    campus_graph["Library"].push_back({ "Cafeteria Junction", 40 });

    campus_graph["Aviation & Aerospace Block"].push_back({ "Academic Junction", 110 });

    campus_graph["Cafeteria Junction"].push_back({ "Library", 40 });
    campus_graph["Cafeteria Junction"].push_back({ "Cafe", 30 });
    campus_graph["Cafeteria Junction"].push_back({ "Ground Cafeteria", 35 });

    campus_graph["Cafe"].push_back({ "Cafeteria Junction", 30 });

    campus_graph["Ground Cafeteria"].push_back({ "Cafeteria Junction", 35 });

    campus_graph["Car Parking"].push_back({ "Central Road", 100 });
    campus_graph["Car Parking"].push_back({ "Sports Complex", 120 });
    campus_graph["Car Parking"].push_back({ "FMC Parking", 150 });

    campus_graph["Sports Complex"].push_back({ "Car Parking", 120 });

    campus_graph["FMC Parking"].push_back({ "Car Parking", 150 });
    campus_graph["FMC Parking"].push_back({ "FMC Building", 60 });

    campus_graph["FMC Building"].push_back({ "FMC Parking", 60 });
}

void print_graph_visual() {
    animated_print_line("\n");
    animated_print_line("========================================================================");
    animated_print_line("           AIR UNIVERSITY ISLAMABAD - CAMPUS MAP");
    animated_print_line("========================================================================");
    animated_print_line("");

    animated_print_line("Main Entrance --120m--> Central Road");
    animated_print_line("                           |");
    animated_print_line("                           |--90m--> Admin Junction --50m--> AUSOM Admin Block");
    animated_print_line("                           |              |");
    animated_print_line("                           |              |--70m--> Mosque");
    animated_print_line("                           |");
    animated_print_line("                           |--140m--> Academic Junction --60m--> A Block");
    animated_print_line("                           |              |");
    animated_print_line("                           |              |--70m--> B Block");
    animated_print_line("                           |              |");
    animated_print_line("                           |              |--80m--> C Block");
    animated_print_line("                           |              |");
    animated_print_line("                           |              |--90m--> Library --40m--> Cafeteria Junction");
    animated_print_line("                           |              |                              |");
    animated_print_line("                           |              |                              |--30m--> Cafe");
    animated_print_line("                           |              |                              |");
    animated_print_line("                           |              |                              |--35m--> Ground Cafeteria");
    animated_print_line("                           |              |");
    animated_print_line("                           |              |--110m--> Aviation & Aerospace Block");
    animated_print_line("                           |");
    animated_print_line("                           |--100m--> Car Parking --120m--> Sports Complex");
    animated_print_line("                                             |");
    animated_print_line("                                             |--150m--> FMC Parking --60m--> FMC Building");
    animated_print_line("");
    animated_print_line("========================================================================");
    animated_print_line("");
}

void display_all_destinations() {
    animated_print_line("\nSelect Destination:");
    animated_print_line("-------------------");
    int counter = 1;
    for (int i = 0; i < all_locations.size(); i++) {
        if (all_locations[i] != "Main Entrance") {
            string line = to_string(counter) + ". " + all_locations[i];
            animated_print_line(line);
            counter++;
        }
    }
}

int get_destination_index(int choice) {
    int counter = 1;
    for (int i = 0; i < all_locations.size(); i++) {
        if (all_locations[i] != "Main Entrance") {
            if (counter == choice) {
                return i;
            }
            counter++;
        }
    }
    return -1;
}

void run_dijkstra() {
    display_all_destinations();

    int choice;
    animated_print("\nEnter destination number: ");
    cin >> choice;

    int dest_index = get_destination_index(choice);
    if (dest_index == -1) {
        animated_print_line("\nInvalid choice!");
        return;
    }

    string destination = all_locations[dest_index];
    string start_node = "Main Entrance";

    unordered_map<string, int> distances;
    unordered_map<string, string> previous_node;
    unordered_map<string, bool> visited;

    for (int i = 0; i < all_locations.size(); i++) {
        distances[all_locations[i]] = INT_MAX;
        visited[all_locations[i]] = false;
    }

    distances[start_node] = 0;

    priority_queue<pair<int, string>, vector<pair<int, string>>, greater<pair<int, string>>> pq;
    pq.push({ 0, start_node });

    while (!pq.empty()) {
        string current = pq.top().second;
        int current_distance = pq.top().first;
        pq.pop();

        if (visited[current]) {
            continue;
        }

        visited[current] = true;

        if (current == destination) {
            break;
        }

        vector<pair<string, int>> neighbors = campus_graph[current];
        for (int i = 0; i < neighbors.size(); i++) {
            string neighbor = neighbors[i].first;
            int weight = neighbors[i].second;

            int new_distance = current_distance + weight;

            if (new_distance < distances[neighbor]) {
                distances[neighbor] = new_distance;
                previous_node[neighbor] = current;
                pq.push({ new_distance, neighbor });
            }
        }
    }

    if (distances[destination] == INT_MAX) {
        animated_print_line("\nNo path found!");
        return;
    }

    vector<string> path;
    string current = destination;
    while (current != start_node) {
        path.push_back(current);
        current = previous_node[current];
    }
    path.push_back(start_node);

    reverse(path.begin(), path.end());

    animated_print_line("\n");
    animated_print_line("========================================================================");
    animated_print_line("                    SHORTEST PATH (DIJKSTRA)");
    animated_print_line("========================================================================");
    animated_print("\nPath: ");
    for (int i = 0; i < path.size(); i++) {
        animated_print(path[i]);
        if (i < path.size() - 1) {
            animated_print(" -> ");
        }
    }
    cout << endl;

    string distance_str = "\nTotal Distance: " + to_string(distances[destination]) + " meters";
    animated_print_line(distance_str);
    animated_print_line("========================================================================");
    animated_print_line("");
}

void run_bfs_full() {
    string start_node = "Main Entrance";

    unordered_map<string, bool> visited;
    for (int i = 0; i < all_locations.size(); i++) {
        visited[all_locations[i]] = false;
    }

    queue<string> q;
    vector<string> traversal_order;

    q.push(start_node);
    visited[start_node] = true;

    while (!q.empty()) {
        string current = q.front();
        q.pop();
        traversal_order.push_back(current);

        vector<pair<string, int>> neighbors = campus_graph[current];
        for (int i = 0; i < neighbors.size(); i++) {
            string neighbor = neighbors[i].first;
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                q.push(neighbor);
            }
        }
    }

    animated_print_line("\n");
    animated_print_line("========================================================================");
    animated_print_line("                 BFS TRAVERSAL (ALL NODES)");
    animated_print_line("========================================================================");
    animated_print("\nTraversal Order: ");
    for (int i = 0; i < traversal_order.size(); i++) {
        animated_print(traversal_order[i]);
        if (i < traversal_order.size() - 1) {
            animated_print(" -> ");
        }
    }
    cout << endl;
    animated_print_line("========================================================================");
    animated_print_line("");
}

void run_bfs_target() {
    display_all_destinations();

    int choice;
    animated_print("\nEnter target node number: ");
    cin >> choice;

    int dest_index = get_destination_index(choice);
    if (dest_index == -1) {
        animated_print_line("\nInvalid choice!");
        return;
    }

    string target = all_locations[dest_index];
    string start_node = "Main Entrance";

    unordered_map<string, bool> visited;
    unordered_map<string, string> parent;
    for (int i = 0; i < all_locations.size(); i++) {
        visited[all_locations[i]] = false;
    }

    queue<string> q;
    vector<string> traversal_order;
    bool found = false;

    q.push(start_node);
    visited[start_node] = true;

    while (!q.empty() && !found) {
        string current = q.front();
        q.pop();
        traversal_order.push_back(current);

        if (current == target) {
            found = true;
            break;
        }

        vector<pair<string, int>> neighbors = campus_graph[current];
        for (int i = 0; i < neighbors.size(); i++) {
            string neighbor = neighbors[i].first;
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                parent[neighbor] = current;
                q.push(neighbor);
            }
        }
    }

    if (!found) {
        animated_print_line("\nTarget not found!");
        return;
    }

    vector<string> path;
    string current = target;
    while (current != start_node) {
        path.push_back(current);
        current = parent[current];
    }
    path.push_back(start_node);
    reverse(path.begin(), path.end());

    animated_print_line("\n");
    animated_print_line("========================================================================");
    animated_print_line("               BFS TRAVERSAL (TILL TARGET)");
    animated_print_line("========================================================================");
    animated_print("\nTraversal Order: ");
    for (int i = 0; i < traversal_order.size(); i++) {
        animated_print(traversal_order[i]);
        if (i < traversal_order.size() - 1) {
            animated_print(" -> ");
        }
    }
    cout << endl;

    animated_print("\nPath to Target: ");
    for (int i = 0; i < path.size(); i++) {
        animated_print(path[i]);
        if (i < path.size() - 1) {
            animated_print(" -> ");
        }
    }
    cout << endl;
    animated_print_line("========================================================================");
    animated_print_line("");
}

void run_bfs() {
    animated_print_line("\n");
    animated_print_line("BFS Options:");
    animated_print_line("A. Traverse all nodes");
    animated_print_line("B. Traverse till target node");
    animated_print("\nEnter choice (A/B): ");

    char choice;
    cin >> choice;

    if (choice == 'A' || choice == 'a') {
        run_bfs_full();
    }
    else if (choice == 'B' || choice == 'b') {
        run_bfs_target();
    }
    else {
        animated_print_line("\nInvalid choice!");
    }
}

void run_dfs_full_helper(string current, unordered_map<string, bool>& visited, vector<string>& traversal_order) {
    visited[current] = true;
    traversal_order.push_back(current);

    vector<pair<string, int>> neighbors = campus_graph[current];
    for (int i = 0; i < neighbors.size(); i++) {
        string neighbor = neighbors[i].first;
        if (!visited[neighbor]) {
            run_dfs_full_helper(neighbor, visited, traversal_order);
        }
    }
}

void run_dfs_full() {
    string start_node = "Main Entrance";

    unordered_map<string, bool> visited;
    for (int i = 0; i < all_locations.size(); i++) {
        visited[all_locations[i]] = false;
    }

    vector<string> traversal_order;

    run_dfs_full_helper(start_node, visited, traversal_order);

    animated_print_line("\n");
    animated_print_line("========================================================================");
    animated_print_line("                 DFS TRAVERSAL (ALL NODES)");
    animated_print_line("========================================================================");
    animated_print("\nTraversal Order: ");
    for (int i = 0; i < traversal_order.size(); i++) {
        animated_print(traversal_order[i]);
        if (i < traversal_order.size() - 1) {
            animated_print(" -> ");
        }
    }
    cout << endl;
    animated_print_line("========================================================================");
    animated_print_line("");
}

bool run_dfs_target_helper(string current, string target, unordered_map<string, bool>& visited, vector<string>& path) {
    visited[current] = true;
    path.push_back(current);

    if (current == target) {
        return true;
    }

    vector<pair<string, int>> neighbors = campus_graph[current];
    for (int i = 0; i < neighbors.size(); i++) {
        string neighbor = neighbors[i].first;
        if (!visited[neighbor]) {
            if (run_dfs_target_helper(neighbor, target, visited, path)) {
                return true;
            }
        }
    }

    path.pop_back();
    return false;
}

void run_dfs_target() {
    display_all_destinations();

    int choice;
    animated_print("\nEnter target node number: ");
    cin >> choice;

    int dest_index = get_destination_index(choice);
    if (dest_index == -1) {
        animated_print_line("\nInvalid choice!");
        return;
    }

    string target = all_locations[dest_index];
    string start_node = "Main Entrance";

    unordered_map<string, bool> visited;
    for (int i = 0; i < all_locations.size(); i++) {
        visited[all_locations[i]] = false;
    }

    vector<string> path;

    bool found = run_dfs_target_helper(start_node, target, visited, path);

    if (!found) {
        animated_print_line("\nTarget not found!");
        return;
    }

    animated_print_line("\n");
    animated_print_line("========================================================================");
    animated_print_line("               DFS TRAVERSAL (TILL TARGET)");
    animated_print_line("========================================================================");
    animated_print("\nPath to Target: ");
    for (int i = 0; i < path.size(); i++) {
        animated_print(path[i]);
        if (i < path.size() - 1) {
            animated_print(" -> ");
        }
    }
    cout << endl;
    animated_print_line("========================================================================");
    animated_print_line("");
}

void run_dfs() {
    animated_print_line("\n");
    animated_print_line("DFS Options:");
    animated_print_line("A. Traverse all nodes");
    animated_print_line("B. Traverse till target node");
    animated_print("\nEnter choice (A/B): ");

    char choice;
    cin >> choice;

    if (choice == 'A' || choice == 'a') {
        run_dfs_full();
    }
    else if (choice == 'B' || choice == 'b') {
        run_dfs_target();
    }
    else {
        animated_print_line("\nInvalid choice!");
    }
}

void display_main_menu() {
    animated_print_line("\n");
    animated_print_line("========================================================================");
    animated_print_line("                         MAIN MENU");
    animated_print_line("========================================================================");
    animated_print_line("1. Find shortest path (Dijkstra)");
    animated_print_line("2. Breadth First Search (BFS)");
    animated_print_line("3. Depth First Search (DFS)");
    animated_print_line("4. Exit");
    animated_print_line("========================================================================");
    animated_print("\nEnter your choice: ");
}

int main() {
    initialize_graph();

    print_graph_visual();

    bool running = true;

    while (running) {
        display_main_menu();

        int choice;
        cin >> choice;

        if (choice == 1) {
            run_dijkstra();
        }
        else if (choice == 2) {
            run_bfs();
        }
        else if (choice == 3) {
            run_dfs();
        }
        else if (choice == 4) {
            animated_print_line("\n");
            animated_print_line("Thank you for using Air University Campus Navigation System!");
            animated_print_line("Goodbye!");
            animated_print_line("\n");
            running = false;
        }
        else {
            animated_print_line("\nInvalid choice! Please try again.");
        }
    }

    return 0;
}