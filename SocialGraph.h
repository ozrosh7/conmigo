#ifndef SOCIALGRAPH_H
#define SOCIALGRAPH_H

#include <iostream>
#include <vector>
#include <unordered_map>
#include <string>
#include <queue>
#include <algorithm>

using namespace std;

class SocialGraph {
private:
    // Adjacency List: Maps a user to a SORTED list of their friends
    unordered_map<string, vector<string>> adjList;

    // Helper: Binary Search to quickly check if an edge exists
    bool isFriend(const string& user1, const string& user2);

public:
    SocialGraph();

    // Core functionality
    void addUser(const string& name);
    void addFriend(const string& user1, const string& user2);
    void showFriends(const string& name);

    // Advanced Algorithms
    void findMutuals(const string& user1, const string& user2); // Two Pointers
    void recommendFriends(const string& name);                  // Hash Map Frequency
    void connectionPath(const string& user1, const string& user2); // BFS Shortest Path
};

#endif
