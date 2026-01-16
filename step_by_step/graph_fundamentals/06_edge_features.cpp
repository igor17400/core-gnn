#include <iostream>
using namespace std;

int main() {
  // Adjacency matrix
  int A[3][3] = {{0, 1, 1}, {1, 0, 1}, {1, 1, 0}};

  // Edge feature 1: distance (km)
  // E1[i][j] = distance of edge i-j, 0 if no edge
  double E_dist[3][3] = {{0, 100, 150}, {100, 0, 200}, {150, 200, 0}};

  // Edge feature 2: speed limit (km/h)
  double E_speed[3][3] = {{0, 120, 80}, {120, 0, 100}, {80, 100, 0}};

  cout << "Adjacency Matrix A:" << endl;
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      cout << A[i][j] << " ";
    }
    cout << endl;
  }

  cout << "\nEdge Distances (km):" << endl;
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      cout << E_dist[i][j] << "\t";
    }
    cout << endl;
  }

  cout << "\nEdge Speed Limits (km/h):" << endl;
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      cout << E_speed[i][j] << "\t";
    }
    cout << endl;
  }

  // Compute travel time for each edge: time = distance / speed
  cout << "\nTravel Times (hours):" << endl;
  for (int i = 0; i < 3; i++) {
    for (int j = i + 1; j < 3; j++) {
      if (A[i][j] == 1) {
        double time = E_dist[i][j] / E_speed[i][j];
        cout << "Edge " << i << "-" << j << ": " << time << " hours" << endl;
      }
    }
  }

  return 0;
}
