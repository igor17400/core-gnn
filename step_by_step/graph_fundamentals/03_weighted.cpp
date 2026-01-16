#include <iostream>
using namespace std;

int main() {
  // Weighted undirected graph
  // A[i][j] = weight of edge, 0 means no edge

  double A[4][4] = {{0.0, 2.5, 1.0, 0.0},
                    {2.5, 0.0, 0.0, 3.0},
                    {1.0, 0.0, 0.0, 0.5},
                    {0.0, 3.0, 0.5, 0.0}};

  cout << "Weighted Adjacency Matrix:" << endl;
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      cout << A[i][j] << "\t";
    }
    cout << endl;
  }

  // List all edges with weights
  cout << "\nEdges:" << endl;
  for (int i = 0; i < 4; i++) {
    for (int j = i + 1; j < 4; j++) { // j > i to avoid duplicates
      if (A[i][j] > 0) {
        cout << i << " -- " << j << " (weight: " << A[i][j] << ")" << endl;
      }
    }
  }

  // Total weight of edges connected to each node
  cout << "\nTotal edge weight per node:" << endl;
  for (int i = 0; i < 4; i++) {
    double total = 0.0;
    for (int j = 0; j < 4; j++) {
      total += A[i][j];
    }
    cout << "Node " << i << ": " << total << endl;
  }

  return 0;
}
