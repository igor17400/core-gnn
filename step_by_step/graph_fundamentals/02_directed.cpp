#include <iostream>
using namespace std;

int main() {
  // Directed graph: edges have direction
  // A[i][j] = 1 means edge from i to j
  //
  // 0 -> 1 -> 2 -> 0 (a cycle)

  int A[3][3] = {{0, 1, 1}, {0, 0, 1}, {1, 0, 0}};

  cout << "Adjacency Matrix:" << endl;
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      cout << A[i][j] << " ";
    }
    cout << endl;
  }

  // Out-degree: edges leaving node (row sum)
  // In-degree: edges entering node (column sum)
  cout << "\nOut-degree and In-degree:" << endl;
  for (int i = 0; i < 3; i++) {
    int out_degree = 0;
    int in_degree = 0;
    for (int j = 0; j < 3; j++) {
      out_degree += A[i][j]; // row i
      in_degree += A[j][i];  // column j
    }
    cout << "Node " << i << ": out=" << out_degree << ", in=" << in_degree
         << endl;
  }

  // Not symmetric
  cout << "\nSymmetric check:" << endl;
  cout << "A[0][1] = " << A[0][1] << ", A[1][0] = " << A[1][0] << endl;
  cout << "A[0][2] = " << A[0][2] << ", A[2][0] = " << A[2][0] << endl;

  return 0;
}
