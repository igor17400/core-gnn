#include <iostream>
using namespace std;

int main() {
  int n_nodes = 4; // authors
  int n_edges = 3; // papers (hyperedges)

  string authors[4] = {"Alice", "Bob", "Carol", "Dave"};
  string papers[3] = {"Paper0", "Paper1", "Paper2"};

  // =============================================
  // Incidence Matrix H
  // H[i][j] = 1 if author i is on paper j
  // =============================================
  int H[4][3] = {
      {1, 0, 1}, // Alice: Paper0, Paper2
      {1, 1, 0}, // Bob: Paper0, Paper1
      {0, 1, 1}, // Carol: Paper1, Paper2
      {0, 1, 0}  // Dave: Paper1 only
  };

  cout << "=== HYPERGRAPH ===" << endl;

  cout << "\nIncidence Matrix H (nodes x hyperedges):" << endl;
  cout << "\t\tP0\tP1\tP2" << endl;
  for (int i = 0; i < n_nodes; i++) {
    cout << authors[i] << "\t\t";
    for (int j = 0; j < n_edges; j++) {
      cout << H[i][j] << "\t";
    }
    cout << endl;
  };

  // =============================================
  // List hyperedges and their members
  // =============================================
  cout << "\nHyperedges (papers and their authors):" << endl;
  for (int j = 0; j < n_edges; j++) {
    cout << papers[j] << ": {";
    bool first = true;
    for (int i = 0; i < n_nodes; i++) {
      if (H[i][j] == 1) {
        if (!first)
          cout << ", ";
        cout << authors[i];
        first = false;
      }
    }
    cout << "}" << endl;
  }

  // =============================================
  // Node degree: how many hyperedges contain this node
  // =============================================
  cout << "\nNode degrees (papers per author):" << endl;
  for (int i = 0; i < n_nodes; i++) {
    int degree = 0;
    for (int j = 0; j < n_edges; j++) {
      degree += H[i][j];
    }
    cout << authors[i] << ": " << degree << endl;
  }

  // =============================================
  // Hyperedge degree: how many nodes in this hyperedge
  // =============================================

  cout << "\nHyperedge degrees (authors per paper):" << endl;
  for (int j = 0; j < n_edges; j++) {
    int degree = 0;
    for (int i = 0; i < n_nodes; i++) {
      degree += H[i][j];
    }
    cout << papers[j] << ": " << degree << endl;
  }

  // =============================================
  // Convert to regular graph: co-authorship
  // Two authors are connected if they share a paper
  // A = H * H^T (with diagonal set to 0)
  // =============================================

  cout << "\n=== DERIVED ADJACENCY ===" << endl;
  cout << "Co-authorship (share a paper):" << endl;

  int A[4][4] = {0};

  for (int i = 0; i < n_nodes; i++) {
    for (int k = 0; k < n_nodes; k++) {
      if (i != k) {
        // Check if i and k share any paper
        for (int j = 0; j < n_edges; j++) {
          if (H[i][j] == 1 && H[k][j] == 1) {
            A[i][j] = 1;
            break;
          }
        }
      }
    }
  }

  cout << "\t\tAlice\tBob  \tCarol\tDave " << endl;
  for (int i = 0; i < n_nodes; i++) {
    cout << authors[i] << "\t\t";
    for (int k = 0; k < n_nodes; k++) {
      cout << A[i][k] << "\t";
    }
    cout << endl;
  }

  return 0;
}
