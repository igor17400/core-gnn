#include <iostream>
using namespace std;

int main() {
  int n = 3;             // nodes
  int node_features = 2; // age, income
  int edge_features = 2; // years_known, trust_score

  // Node labels (for readability)
  string names[3] = {"Alice", "Bob", "Carol"};

  // =============================================
  // A: Adjacency Matrix (structure)
  // =============================================
  int A[3][3] = {{0, 1, 1}, {1, 0, 1}, {1, 1, 0}};

  // =============================================
  // X: Node Features (annotations)
  // X[i][f] = feature f of node i
  // Features: [age, income(k)]
  // =============================================
  double X[3][2] = {
      {28, 65}, // Alice: 28 years old, 65k income
      {35, 85}, // Bob: 35 years old, 85k income
      {42, 72}  // Carol: 42 years old, 72k income
  };

  // =============================================
  // E: Edge Features (annotations)
  // E_years[i][j] = years known
  // E_trust[i][j] = trust score (0 to 1)
  // =============================================
  double E_years[3][3] = {{0, 5, 10}, {5, 0, 3}, {10, 3, 0}};

  double E_trust[3][3] = {{0.0, 0.8, 0.9}, {0.8, 0.0, 0.6}, {0.9, 0.6, 0.0}};

  // =============================================
  // Print the complete annotated graph
  // =============================================

  cout << "=== ANNOTATED GRAPH ===" << endl;

  cout << "\nA: Adjacency Matrix" << endl;
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      cout << A[i][j] << " ";
    }
    cout << endl;
  }

  cout << "\nX: Node Features" << endl;
  cout << "Name\tAge\tIncome" << endl;
  for (int i = 0; i < n; i++) {
    cout << names[i] << "\t" << X[i][0] << "\t" << X[i][1] << endl;
  }

  cout << "\nE: Edge Features" << endl;
  for (int i = 0; i < n; i++) {
    for (int j = i + 1; j < n; j++) {
      if (A[i][j] == 1) {
        cout << names[i] << " -- " << names[j] << ": ";
        cout << "years=" << E_years[i][j] << ", ";
        cout << "trust=" << E_trust[i][j] << endl;
      }
    }
  }

  // =============================================
  // Why this matters for deep learning
  // =============================================

  cout << "\n=== DIMENSIONS ===" << endl;
  cout << "A: " << n << " x " << n << " (structure)" << endl;
  cout << "X: " << n << " x " << node_features << " (node features)" << endl;
  cout << "E: " << n << " x " << n << " x " << edge_features
       << " (edge features)" << endl;

  return 0;
}
