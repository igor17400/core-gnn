#include <iostream>
using namespace std;

int main() {
  // Graph: 3 nodes, 3 edges forming a triangle
  //
  //     0
  //    / \
  //   1---2
  //
  // Edges: {0,1}, {0,2}, {1,2}
  // Undirected: if i connects to j, then j connects to i

  int A[3][3] = {{0, 1, 1}, {1, 0, 1}, {1, 1, 0}};

  cout << "Adjacency Matrix:" << endl;
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      cout << A[i][j] << " ";
    }
    cout << endl;
  }

  // Degree: number of neighbors per node
  cout << "\nDegree of each node:" << endl;
  for (int i = 0; i < 3; i++) {
    int degree = 0;
    for (int j = 0; j < 3; j++) {
      degree += A[i][j];
    }
    cout << "Node " << i << ": " << degree << endl;
  }

  // Undirected graphs have symmetric matrices
  cout << "\nSymmetry check:" << endl;
  cout << "A[0][1] = " << A[0][1] << ", A[1][0] = " << A[1][0] << endl;
  cout << "A[0][2] = " << A[0][2] << ", A[2][0] = " << A[2][0] << endl;

  return 0;
}
