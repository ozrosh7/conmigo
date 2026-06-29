#include "SocialGraph.h"
#include <iostream>
#include <vector>

using namespace std;

// Split input string into tokens, respecting double quotes for multi-word names
vector<string> splitInput(const string& input) {
    vector<string> tokens;
    string currentToken = "";
    bool inQuotes = false;
    
    for (size_t i = 0; i < input.length(); i++) {
        char c = input[i];
        if (c == '"') {
            inQuotes = !inQuotes; // Toggle quote state
        } else if (c == ' ' && !inQuotes) {
            if (!currentToken.empty()) {
                tokens.push_back(currentToken);
                currentToken = "";
            }
        } else {
            currentToken += c;
        }
    }
    if (!currentToken.empty()) {
        tokens.push_back(currentToken);
    }
    return tokens;
}

int main() {
    SocialGraph graph;
    string input;

    cout << "=== Conmigo: Social Network ===" << endl;
    cout << "Type 'help' for available commands." << endl;
    cout << endl;

    while (true) {
        cout << "conmigo> ";
        if (!getline(cin, input)) break;    // EOF check

        vector<string> tokens = splitInput(input);
        if (tokens.empty()) continue;

        string cmd = tokens[0];

        if (cmd == "exit" || cmd == "quit") {
            cout << "Goodbye!" << endl;
            break;
        }
        else if (cmd == "help") {
            cout << "Available commands:" << endl;
            cout << "  add_user <name>            Create a new user node" << endl;
            cout << "  add_friend <n1> <n2>       Create an undirected friendship edge" << endl;
            cout << "  show <name>                List all friends of a user" << endl;
            cout << "  mutuals <n1> <n2>          Find mutual friends (Two Pointers)" << endl;
            cout << "  recommend <name>           Suggest friends (Hashing frequencies)" << endl;
            cout << "  connection <n1> <n2>       Find shortest path (BFS)" << endl;
            cout << "  clear                      Clear screen" << endl;
            cout << "  exit                       Exit simulator" << endl;
        }
        else if (cmd == "add_user") {
            if (tokens.size() < 2) {
                cout << "Usage: add_user <name>" << endl;
            } else {
                graph.addUser(tokens[1]);
            }
        }
        else if (cmd == "add_friend") {
            if (tokens.size() < 3) {
                cout << "Usage: add_friend <name1> <name2>" << endl;
            } else {
                graph.addFriend(tokens[1], tokens[2]);
            }
        }
        else if (cmd == "show") {
            if (tokens.size() < 2) {
                cout << "Usage: show <name>" << endl;
            } else {
                graph.showFriends(tokens[1]);
            }
        }
        else if (cmd == "mutuals") {
            if (tokens.size() < 3) {
                cout << "Usage: mutuals <name1> <name2>" << endl;
            } else {
                graph.findMutuals(tokens[1], tokens[2]);
            }
        }
        else if (cmd == "recommend") {
            if (tokens.size() < 2) {
                cout << "Usage: recommend <name>" << endl;
            } else {
                graph.recommendFriends(tokens[1]);
            }
        }
        else if (cmd == "connection") {
            if (tokens.size() < 3) {
                cout << "Usage: connection <name1> <name2>" << endl;
            } else {
                graph.connectionPath(tokens[1], tokens[2]);
            }
        }
        else if (cmd == "clear") {
            cout << "\033[2J\033[H";    // ANSI clear screen
        }
        else {
            cout << cmd << ": command not found" << endl;
        }
    }

    return 0;
}
