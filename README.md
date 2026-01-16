# Core GNN - Learning Graph Neural Networks from Scratch in C++

## Project Overview

This project implements Graph Neural Networks (GNNs) in C++ **from scratch** to deeply understand the mathematics and mechanics behind GNNs. The focus is on **learning and comprehension** rather than efficiency or production-ready code.

### Why C++ and From Scratch?

- **Deep Understanding**: Implementing matrix operations, backpropagation, and gradient descent manually forces understanding of every computation
- **No Black Boxes**: Every operation is explicit and inspectable
- **Educational Focus**: Step-by-step implementation with simple, readable code

## Learning Goals

1. Understand **message passing** and **neighborhood aggregation** in graphs
2. Implement **graph convolution** operations manually
3. Learn **backpropagation through graph structures**
4. Grasp how **graph topology** affects neural network computations
5. Master the mathematics behind GCN layers: `H' = σ(Â · H · W)`

## Implementation Plan

### Phase 1: Mathematical Foundations (Building Blocks)

**Goal**: Implement the basic mathematical operations needed for GNNs

#### Step 1.1: Matrix Class
- **File**: `include/matrix.h`, `src/matrix.cpp`
- **What to implement**:
  - Matrix data structure (2D array storage)
  - Matrix multiplication (manual triple nested loop)
  - Matrix transpose
  - Element-wise operations (addition, multiplication)
  - Random initialization
  - Print function for debugging
- **Why**: GNNs are fundamentally matrix operations. Understanding matrix multiplication is crucial.
- **Test**: Multiply two small 3x3 matrices and verify results manually

#### Step 1.2: Activation Functions
- **File**: `include/activations.h`, `src/activations.cpp`
- **What to implement**:
  - ReLU: `f(x) = max(0, x)` and derivative `f'(x)`
  - Softmax: `f(x_i) = exp(x_i) / Σexp(x_j)` for probability distributions
  - Apply activation element-wise to matrices
- **Why**: Non-linearity is essential for neural networks to learn complex patterns
- **Test**: Apply ReLU to `[-2, -1, 0, 1, 2]` and verify output is `[0, 0, 0, 1, 2]`

#### Step 1.3: Simple Test Harness
- **File**: `main.cpp`
- **What to implement**:
  - Test matrix operations
  - Test activation functions
  - Print results to console
- **Why**: Verify each component works before moving to GNNs

---

### Phase 2: Graph Representation

**Goal**: Understand how graphs are represented mathematically

#### Step 2.1: Graph Class
- **File**: `include/graph.h`, `src/graph.cpp`
- **What to implement**:
  - **Adjacency Matrix (A)**: N×N matrix where A[i][j] = 1 if edge exists
  - **Node Feature Matrix (X)**: N×F matrix where each row is a node's features
  - **Degree Matrix (D)**: Diagonal matrix with node degrees
  - **Self-loops**: Add identity matrix to A: `A_tilde = A + I`
  - **Normalization**: Compute `Â = D^(-1/2) · A_tilde · D^(-1/2)`
- **Why**: This is the **key to understanding GNNs** - normalization ensures neighbors contribute equally regardless of degree
- **Test**: Create a simple 3-node triangle graph and compute Â manually

**Key Insight**: The normalized adjacency matrix Â is what makes message passing work. It averages neighbor features weighted by graph structure.

---

### Phase 3: GCN Layer (The Core!)

**Goal**: Implement the fundamental GCN operation

#### Step 3.1: GCN Layer Forward Pass
- **File**: `include/gcn_layer.h`, `src/gcn_layer.cpp`
- **What to implement**:
  - Weight matrix W (randomly initialized)
  - Bias vector b
  - Forward computation: `H_out = σ(Â · H_in · W + b)`
    - Â: normalized adjacency (from graph)
    - H_in: input features (N × F_in)
    - W: learnable weights (F_in × F_out)
    - σ: activation function (ReLU)
  - Store intermediate values (for backprop later)
- **Why**: This IS the Graph Convolutional Network! Understanding this formula is the goal.
- **Test**:
  - 3 nodes, 2 input features, 4 output features
  - Print H_in, Â, W, and H_out
  - Manually verify one row of H_out

**What's Happening**: Each node aggregates features from its neighbors (via Â), transforms them (via W), and applies non-linearity (via σ).

---

### Phase 4: Training (Backpropagation)

**Goal**: Make the network learn by computing gradients

#### Step 4.1: Loss Function
- **File**: `include/loss.h`, `src/loss.cpp`
- **What to implement**:
  - Cross-entropy loss for node classification: `L = -Σ y_i · log(ŷ_i)`
  - Gradient of loss w.r.t. predictions
- **Why**: Loss measures how wrong predictions are; gradients tell us how to improve

#### Step 4.2: Backward Pass (Backpropagation)
- **File**: Update `src/gcn_layer.cpp`
- **What to implement**:
  - Gradient w.r.t. weights: `dL/dW = H_in^T · Â^T · dL/dH_out`
  - Gradient w.r.t. input: `dL/dH_in = Â · dL/dH_out · W^T`
  - Chain rule through activation function
- **Why**: This is how learning happens - compute how each weight affects the loss
- **Test**: Use numerical gradient checking (finite differences)

#### Step 4.3: Optimizer
- **File**: `include/optimizer.h`, `src/optimizer.cpp`
- **What to implement**:
  - Stochastic Gradient Descent (SGD): `W = W - learning_rate · dL/dW`
  - Update weights and biases
- **Why**: Gradients tell us the direction; optimizer takes the step
- **Test**: Verify weights change after one update

---

### Phase 5: Multi-Layer GCN

**Goal**: Stack layers to create a full neural network

#### Step 5.1: Two-Layer GCN
- **File**: `include/gcn.h`, `src/gcn.cpp`
- **What to implement**:
  - Layer 1: Input features → Hidden features (e.g., 3 → 16)
  - Layer 2: Hidden features → Class predictions (e.g., 16 → 2)
  - Forward pass through both layers
  - Backward pass through both layers (reverse order)
  - Training loop:
    ```
    for each epoch:
        1. Forward pass
        2. Compute loss
        3. Backward pass
        4. Update weights
        5. Print loss
    ```
- **Why**: Stacking layers allows learning hierarchical graph representations
- **Test**: Overfit a tiny 4-node graph (loss should go to ~0)

---

### Phase 6: Real Example & Visualization

**Goal**: Apply GCN to a real (small) dataset

#### Step 6.1: Karate Club Dataset
- **File**: `examples/karate_club.cpp`
- **What to implement**:
  - Zachary's Karate Club graph (34 nodes, 2 communities)
  - Hardcode adjacency matrix (78 edges)
  - Simple node features (degree, clustering coefficient, or one-hot)
  - Train GCN to classify nodes into 2 communities
  - Print accuracy
- **Why**: Classic benchmark - small enough to debug, complex enough to be interesting
- **Test**: Should achieve >70% accuracy after training

#### Step 6.2: Python Visualization (Optional)
- **File**: `vis/plot.py`
- **What to implement**:
  - C++ saves node embeddings (hidden layer outputs) to CSV
  - Python loads CSV and plots with matplotlib
  - Color nodes by predicted class
- **Why**: Visualizing embeddings shows how GCN separates communities
- **Test**: Plot should show two clusters

---

## Project Structure

```
core-gnn/
├── README.md                 # This file
├── Makefile                  # Simple build system
├── main.cpp                  # Test harness for components
├── include/                  # Header files
│   ├── matrix.h
│   ├── activations.h
│   ├── graph.h
│   ├── gcn_layer.h
│   ├── loss.h
│   ├── optimizer.h
│   └── gcn.h
├── src/                      # Implementation files
│   ├── matrix.cpp
│   ├── activations.cpp
│   ├── graph.cpp
│   ├── gcn_layer.cpp
│   ├── loss.cpp
│   ├── optimizer.cpp
│   └── gcn.cpp
├── examples/                 # Full examples
│   └── karate_club.cpp
└── vis/                      # Visualization scripts
    └── plot.py
```

**Total: ~12 files** - each focused and understandable

---

## Key Concepts to Learn

### 1. Message Passing
- Each node receives messages from neighbors
- Messages are neighbor features
- Aggregation: weighted average via Â

### 2. Graph Convolution Formula
```
H^(l+1) = σ(Â · H^(l) · W^(l))
```
- **Â**: Normalized adjacency (encodes graph structure)
- **H^(l)**: Node features at layer l
- **W^(l)**: Learnable weights at layer l
- **σ**: Non-linear activation (ReLU)

### 3. Why Normalization Matters
- Without normalization: high-degree nodes dominate
- D^(-1/2) · A · D^(-1/2): symmetric normalization
- Ensures neighbors contribute proportionally

### 4. Backpropagation Through Graphs
- Gradients flow backwards through layers
- Graph structure (Â) affects gradient flow
- Chain rule applies just like standard neural networks

---

## Development Approach

### Incremental & Interactive
1. **Implement one component at a time** (e.g., Matrix class first)
2. **Test immediately** with print statements and simple examples
3. **Verify manually** for small inputs before moving on
4. **Add complexity gradually** (1 layer → 2 layers → full training)

### Debugging Strategy
- Print intermediate values everywhere
- Start with tiny graphs (3-4 nodes)
- Check shapes of all matrices
- Verify one computation by hand
- Use simple, predictable inputs (e.g., all 1s)

### Learning Checkpoints
After each phase, you should be able to answer:
- **Phase 1**: How does matrix multiplication work?
- **Phase 2**: What does the normalized adjacency matrix represent?
- **Phase 3**: How does a node aggregate neighbor information?
- **Phase 4**: How do gradients flow through graph convolutions?
- **Phase 5**: How do multiple layers create hierarchical representations?
- **Phase 6**: Can GCNs discover graph communities?

---

## Mathematical Background

### GCN Forward Pass (One Layer)
```
Input:  H_in (N × F_in)   - Node features
        Â (N × N)         - Normalized adjacency
        W (F_in × F_out)  - Weights

Step 1: Aggregate neighbors
        H_agg = Â · H_in               (N × F_in)

Step 2: Transform features
        H_trans = H_agg · W            (N × F_out)

Step 3: Non-linearity
        H_out = ReLU(H_trans)          (N × F_out)
```

### GCN Backward Pass (Gradients)
```
Given:  dL/dH_out (N × F_out) - Gradient from next layer

Step 1: Backprop through ReLU
        dL/dH_trans = dL/dH_out ⊙ ReLU'(H_trans)

Step 2: Gradient w.r.t. weights
        dL/dW = H_agg^T · dL/dH_trans   (F_in × F_out)

Step 3: Gradient w.r.t. input
        dL/dH_in = Â · (dL/dH_trans · W^T)  (N × F_in)
```

---

## Next Steps

1. **Start with Phase 1.1**: Implement the Matrix class
2. **Test thoroughly**: Print matrices, verify multiplication
3. **Move to Phase 1.2**: Implement ReLU and Softmax
4. **Iterate**: Build one piece, test, understand, repeat

---

## Resources

### Papers
- **Kipf & Welling (2017)**: "Semi-Supervised Classification with Graph Convolutional Networks" - The original GCN paper

### Datasets
- **Karate Club**: 34 nodes, 78 edges, 2 communities
- **Cora**: 2708 nodes, 5429 edges, 7 classes (future extension)

### Math Review
- Linear algebra: Matrix multiplication, transpose
- Calculus: Chain rule, partial derivatives
- Graph theory: Adjacency matrix, degree matrix

---

## Philosophy

This project prioritizes **understanding over performance**. Every operation is explicit. Every matrix is printable. Every gradient is verifiable. The goal is to build intuition for how GNNs work at a fundamental level.

**Enjoy the journey of learning!**
