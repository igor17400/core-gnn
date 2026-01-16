#include <iostream>
using namespace std;

int main() {
  // Graph: node 0 connects to 1, 2, 3
  int A[4][4] = {{0, 1, 1, 1}, {1, 0, 0, 0}, {1, 0, 0, 0}, {1, 0, 0, 0}};

  // Degree matrix: diagonal matrix of node degrees
  int D[4][4] = {0}; // Initialize all to zero

  // Compute the degree for each node
  for (int i = 0; i < 4; i++) {
    int degree = 0;
    for (int j = 0; j < 4; j++) {
      degree += A[i][j];
    }
    D[i][i] = degree; // Only diagonal is non-zero
  }

  cout << "Adjacency Matrix A:" << endl;
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      cout << A[i][j] << " ";
    }
    cout << endl;
  }

  cout << "\nDegree Matrix D:" << endl;
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      cout << D[i][j] << " ";
    }
    cout << endl;
  }

  cout << "\nDegrees:" << endl;
  for (int i = 0; i < 4; i++) {
    cout << "Node " << i << ": " << D[i][i] << endl;
  }

  return 0;
}
