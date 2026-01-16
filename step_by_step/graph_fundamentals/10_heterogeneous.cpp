#include <iostream>
using namespace std;

int main() {
  // Node counts by type
  int n_users = 2;
  int n_movies = 2;
  int n_actors = 2;

  // Node labels
  string users[2] = {"U0", "U1"};
  string movies[2] = {"M0", "M1"};
  string actors[2] = {"A0", "A1"};

  // =============================================
  // Adjacency matrices per relation type
  // =============================================

  // "watched": User -> Movie (2 users x 2 movies)
  int watched[2][2] = {
      {1, 0}, // U0 watched M0
      {1, 1}, // U1 watched M0, M1
  };

  // "acted_in": Actor -> Movie (2 actors x 2 movies)
  int acted_in[2][2] = {
      {1, 1}, // A0 acted in M0, M1
      {0, 1}  // A1 acted in M1
  };

  // =============================================
  // Node features by type
  // =============================================

  // User features: [age]
  double X_user[2][1] = {{25}, {34}};

  // Movie features: [year, rating]
  double X_movie[2][2] = {{2020, 8.5}, {2022, 7.2}};

  // Actor features: [age, awards]
  double X_actor[2][2] = {{45, 3}, {38, 1}};

  // =============================================
  // Print the heterogeneous graph
  // =============================================

  cout << "=== HETEROGENEOUS GRAPH ===" << endl;

  cout << "\nNode Types:" << endl;
  cout << "  Users: " << n_users << endl;
  cout << "  Movies: " << n_movies << endl;
  cout << "  Actors: " << n_actors << endl;

  cout << "\nEdge Types:" << endl;
  cout << "  watched (User -> Movie)" << endl;
  cout << "  acted_in (Actor -> Movie)" << endl;

  cout << "\n--- Relation: watched ---" << endl;
  for (int i = 0; i < n_users; i++) {
    for (int j = 0; j < n_movies; j++) {
      if (watched[i][j] == 1) {
        cout << users[i] << " --watched--> " << movies[j] << endl;
      }
    }
  }

  cout << "\n--- Relation: acted_in ---" << endl;
  for (int i = 0; i < n_actors; i++) {
    for (int j = 0; j < n_movies; j++) {
      if (acted_in[i][j] == 1) {
        cout << actors[i] << " --acted_in--> " << movies[j] << endl;
      }
    }
  }

  cout << "\n--- Node Features ---" << endl;

  cout << "\nUsers [age]:" << endl;
  for (int i = 0; i < n_users; i++) {
    cout << "  " << users[i] << ": " << X_user[i][0] << endl;
  }

  cout << "\nMovies [year, rating]:" << endl;
  for (int i = 0; i < n_movies; i++) {
    cout << "  " << movies[i] << ": " << X_movie[i][0] << ", " << X_movie[i][1]
         << endl;
  }

  cout << "\nActors [age, awards]:" << endl;
  for (int i = 0; i < n_actors; i++) {
    cout << "  " << actors[i] << ": " << X_actor[i][0] << ", " << X_actor[i][1]
         << endl;
  }

  // =============================================
  // Key difference from homogeneous graphs
  // =============================================

  cout << "\n=== KEY INSIGHT ===" << endl;
  cout << "Heterogeneous graphs have:" << endl;
  cout << "  - Multiple node types (different feature dimensions)" << endl;
  cout << "  - Multiple edge types (separate adjacency matrices)" << endl;
  cout << "  - Relations as triplets: (source_type, edge_type, target_type)"
       << endl;

  return 0;
}
