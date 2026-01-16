#include <iostream>
using namespace std;

int main() {

  // Original graph: 4 nodes, 5 edges
  int A[4][4] = {{0, 1, 1, 1}, {1, 0, 0, 1}, {1, 0, 0, 1}, {1, 1, 1, 0}};

  cout << "Original Graph A:" << endl;
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      cout << A[i][j] << " ";
    }
    cout << endl;
  }

  // =============================================
  // SPANNING SUBGRAPH: all nodes, some edges
  // Keep only edges: (0,1), (1,3), (2,3)
  // =============================================

  int S[4][4] = {{0, 1, 0, 0}, {1, 0, 0, 1}, {0, 0, 0, 1}, {0, 1, 1, 0}};
  cout << "\nSpanning Subgraph S (all nodes, fewer edges):" << endl;
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      cout << S[i][j] << " ";
    }
    cout << endl;
  }

  // =============================================
  // INDUCED SUBGRAPH: some nodes, all their edges
  // Keep only nodes: 0, 1, 3
  // Include all edges between them from original
  // =============================================
  int nodes[] = {0, 1, 3}; // Nodes to keep
  int n_sub = 3;

  int I_sub[3][3] = {0};
  for (int i = 0; i < n_sub; i++) {
    for (int j = 0; j < n_sub; j++) {
      // Get edge from original graph
      I_sub[i][j] = A[nodes[i]][nodes[j]];
    }
  }

  cout << "\nInduced Subgraph (nodes 0,1,3 only):" << endl;
  cout << "  0 1 3" << endl;
  for (int i = 0; i < n_sub; i++) {
    cout << nodes[i] << " ";
    for (int j = 0; j < n_sub; j++) {
      cout << I_sub[i][j] << " ";
    }
    cout << endl;
  }

  // Verify: original had edge 0-1, 0-3, 1-3
  // Induced subgraph should have all three
  cout << "\nEdges in induced subgraph:" << endl;
  for (int i = 0; i < n_sub; i++) {
    for (int j = i + 1; j < n_sub; j++) {
      if (I_sub[i][j] == 1) {
        cout << nodes[i] << " -- " << nodes[j] << endl;
      }
    }
  }
  return 0;
}
