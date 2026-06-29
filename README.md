# Social Network Friend Recommender

A C++ project simulating the backend of a social network, using Graph theory, Two Pointers, and Breadth-First Search (BFS) to efficiently compute friendships and recommendations.

## Build & Run

```bash
make
./social_network
```

## Features and Algorithms

| Feature | Algorithm / Data Structure | Time Complexity |
|---------|----------------------------|-----------------|
| Graph Storage | Adjacency List (`unordered_map`) | O(1) lookups |
| Mutual Friends | **Two Pointers** on sorted arrays | O(N) |
| Friend Recommendations | Frequency Hashing (Friends of Friends) | O(V + E) |
| Degrees of Separation | **BFS** (Shortest Path on unweighted graph) | O(V + E) |

## Example Session

```
social> add_user Alice
social> add_user Bob
social> add_user Charlie
social> add_user David

social> add_friend Alice Bob
social> add_friend Bob Charlie
social> add_friend Charlie David

social> mutuals Alice Charlie
Mutual friends between Alice and Charlie:
  - Bob

social> recommend Alice
Recommendations for Alice:
  - Charlie (1 mutual friends)

social> connection Alice David
Connection path (3 degrees of separation):
Alice -> Bob -> Charlie -> David
```
