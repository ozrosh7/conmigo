#include "SocialGraph.h"

SocialGraph::SocialGraph() {}

// ========================================================
// Helper: Binary Search to check if an edge exists
// Time: O(log F) where F = number of friends
// ========================================================
bool SocialGraph::isFriend(const string& user1, const string& user2) {
    if (adjList.find(user1) == adjList.end()) return false;
    const auto& friends = adjList[user1];
    return binary_search(friends.begin(), friends.end(), user2);
}

// ========================================================
// Hash Map Insertion
// Time: O(1) average
// ========================================================
void SocialGraph::addUser(const string& name) {
    if (adjList.find(name) != adjList.end()) {
        cout << "User '" << name << "' already exists." << endl;
        return;
    }
    adjList[name] = vector<string>();
    cout << "Added user: " << name << endl;
}

// ========================================================
// Array Insertion + Sort
// Time: O(F log F) to keep the array sorted (required for Two Pointers)
// ========================================================
void SocialGraph::addFriend(const string& user1, const string& user2) {
    if (adjList.find(user1) == adjList.end() || adjList.find(user2) == adjList.end()) {
        cout << "Error: Both users must exist." << endl;
        return;
    }
    if (user1 == user2) {
        cout << "Error: User cannot be friends with themselves." << endl;
        return;
    }
    if (isFriend(user1, user2)) {
        cout << user1 << " and " << user2 << " are already friends." << endl;
        return;
    }

    // Add undirected edge
    adjList[user1].push_back(user2);
    adjList[user2].push_back(user1);

    // Keep vectors sorted for the Two Pointers algorithm
    sort(adjList[user1].begin(), adjList[user1].end());
    sort(adjList[user2].begin(), adjList[user2].end());

    cout << user1 << " and " << user2 << " are now friends!" << endl;
}

// ========================================================
// Hash Map Lookup
// Time: O(1)
// ========================================================
void SocialGraph::showFriends(const string& name) {
    if (adjList.find(name) == adjList.end()) {
        cout << "User '" << name << "' not found." << endl;
        return;
    }
    const auto& friends = adjList[name];
    cout << name << "'s friends (" << friends.size() << "):" << endl;
    for (const string& f : friends) {
        cout << "  - " << f << endl;
    }
}

// ========================================================
// Mutual Friends using Two Pointers
// Time: O(N) where N = total friends of both users combined
// Better than O(N^2) nested loops!
// ========================================================
void SocialGraph::findMutuals(const string& user1, const string& user2) {
    if (adjList.find(user1) == adjList.end() || adjList.find(user2) == adjList.end()) {
        cout << "Error: Both users must exist." << endl;
        return;
    }

    const auto& friends1 = adjList[user1];
    const auto& friends2 = adjList[user2];

    vector<string> mutuals;

    // Two Pointers technique on two sorted arrays
    int i = 0, j = 0;
    while (i < (int)friends1.size() && j < (int)friends2.size()) {
        if (friends1[i] == friends2[j]) {
            mutuals.push_back(friends1[i]);
            i++;
            j++;
        } else if (friends1[i] < friends2[j]) {
            i++;
        } else {
            j++;
        }
    }

    cout << "Mutual friends between " << user1 << " and " << user2 << ":" << endl;
    if (mutuals.empty()) {
        cout << "  None" << endl;
    } else {
        for (const string& m : mutuals) {
            cout << "  - " << m << endl;
        }
    }
}

// ========================================================
// Friend Recommendations using Hash Map Frequency
// Time: O(V + E) for 2nd-degree exploration
// ========================================================
void SocialGraph::recommendFriends(const string& name) {
    if (adjList.find(name) == adjList.end()) {
        cout << "User '" << name << "' not found." << endl;
        return;
    }

    // Count frequency of "friends of friends"
    unordered_map<string, int> recommendationScores;
    const auto& myFriends = adjList[name];

    for (const string& friendName : myFriends) {
        for (const string& friendOfFriend : adjList[friendName]) {
            // Exclude myself and people I'm already friends with
            if (friendOfFriend != name && !isFriend(name, friendOfFriend)) {
                recommendationScores[friendOfFriend]++;
            }
        }
    }

    if (recommendationScores.empty()) {
        cout << "No recommendations for " << name << " at this time." << endl;
        return;
    }

    // Sort recommendations by score (highest first)
    vector<pair<string, int>> rankedRecs(recommendationScores.begin(), recommendationScores.end());
    sort(rankedRecs.begin(), rankedRecs.end(), [](const pair<string, int>& a, const pair<string, int>& b) {
        return a.second > b.second; // Descending order
    });

    cout << "Recommendations for " << name << ":" << endl;
    for (int i = 0; i < min(3, (int)rankedRecs.size()); i++) {
        cout << "  - " << rankedRecs[i].first << " (" << rankedRecs[i].second << " mutual friends)" << endl;
    }
}

// ========================================================
// Shortest Path (Degrees of Separation) using BFS
// Time: O(V + E)
// ========================================================
void SocialGraph::connectionPath(const string& start, const string& target) {
    if (adjList.find(start) == adjList.end() || adjList.find(target) == adjList.end()) {
        cout << "Error: Both users must exist." << endl;
        return;
    }
    if (start == target) {
        cout << start << " is the same person!" << endl;
        return;
    }

    queue<string> q;
    unordered_map<string, string> parent; // Tracks the path: parent[node] = previous_node
    unordered_map<string, bool> visited;

    q.push(start);
    visited[start] = true;
    bool found = false;

    // Standard BFS traversal
    while (!q.empty()) {
        string current = q.front();
        q.pop();

        if (current == target) {
            found = true;
            break;
        }

        for (const string& neighbor : adjList[current]) {
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                parent[neighbor] = current;
                q.push(neighbor);
            }
        }
    }

    if (!found) {
        cout << "No connection path exists between " << start << " and " << target << "." << endl;
        return;
    }

    // Backtrack to reconstruct the path
    vector<string> path;
    string curr = target;
    while (curr != start) {
        path.push_back(curr);
        curr = parent[curr];
    }
    path.push_back(start);
    reverse(path.begin(), path.end());

    // Print path
    cout << "Connection path (" << path.size() - 1 << " degrees of separation):" << endl;
    for (int i = 0; i < (int)path.size(); i++) {
        cout << path[i];
        if (i < (int)path.size() - 1) cout << " -> ";
    }
    cout << endl;
}
