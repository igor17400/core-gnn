#include <iostream>
using namespace std;

int main() {
  int n = 4;

  // Build complete graph: connect every node to every other
  int A[4][4] = {0};

  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      if (i != j) {
        A[i][j] = 1;
      }
    }
  }

  cout << "Complete Graph (n=4):" << endl;
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      cout << A[i][j] << " ";
    }
    cout << endl;
  }

  // Count edges
  int edges = 0;
  for (int i = 0; i < n; i++) {
    for (int j = i + 1; j < n; j++) {
      if (A[i][j] == 1) {
        edges++;
      }
    }
  }
  cout << "\nNumber of edges: " << edges << endl;
  cout << "Formula n(n-1)/2 = " << n * (n - 1) / 2 << endl;

  // Every node has degree n-1
  cout << "\nDegrees:" << endl;
  for (int i = 0; i < n; i++) {
    int degree = 0;
    for (int j = 0; j < n; j++) {
      degree += A[i][j];
    }
    cout << "Node " << i << ": " << degree << endl;
  }

  return 0;
}
