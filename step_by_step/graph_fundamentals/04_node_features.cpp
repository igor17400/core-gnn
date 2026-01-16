#include <iostream>
using namespace std;

int main() {
  // Graph structure (Adjacency)
  int A[3][3] = {{0, 1, 1}, {1, 0, 0}, {1, 0, 0}};

  // Node features: 3 nodes, 2 features (age, income)
  // H[i][j] = feature j of node i
  double H[3][3] = {
      {25, 40}, // Node 0: age = 25, income = 50k
      {32, 75}, // Node 1: age = 32, income = 75
      {45, 60}  // Node 2: age = 45, income = 60k
  };

  cout << "Adjacency Matrix A (3x3):" << endl;
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      cout << A[i][j] << " ";
    }
    cout << endl;
  }

  cout << "\nFeature Matrix H (3x3):" << endl;
  cout << "Node\tAge\tIncome" << endl;
  for (int i = 0; i < 3; i++) {
    cout << i << "\t" << H[i][0] << "\t" << H[i][1] << endl;
  }

  // Averge feature values across all nodes
  cout << "\nAverage features:" << endl;
  for (int j = 0; j < 2; j++) {
    double sum = 0;
    for (int i = 0; i < 3; i++) {
      sum += H[i][j];
    }
    cout << "Feature " << j << ": " << sum / 3 << endl;
  }

  return 0;
}
