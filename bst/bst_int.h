#ifndef BST_INT_H
#define BST_INT_H

#include <iostream>
#include <stack>
#include <queue>

// 1.1: Define Node - PUBLIC
struct IntBSTNode {
    int data;
    IntBSTNode* left;
    IntBSTNode* right;
    IntBSTNode* parent;  // For rotations

    // Constructors
    explicit IntBSTNode(int value)
        : data(value), left(nullptr), right(nullptr), parent(nullptr) {}

    // Helper
    bool is_leaf() const { return !left && !right; }
    bool has_one_child() const { return (left && !right) || (!left && right); }
};

// 1.2: BST Class - Simple public interface (nodes exposed)
class IntBST {
private:
    IntBSTNode* root;
    int node_count;
    bool recursive;

    // Private recursive helpers
    IntBSTNode* insert_recursive(IntBSTNode* node, int value);
    IntBSTNode* find_recursive(IntBSTNode* node, int value) const;
    IntBSTNode* remove_recursive(IntBSTNode* node, int value);
    IntBSTNode* find_min(IntBSTNode* node) const;
    IntBSTNode* find_max(IntBSTNode* node) const;

    // copy and clear helpers
    void destroy_recursive(IntBSTNode* node);
    IntBSTNode* copy_recursive(IntBSTNode* node) const;


    // traversals recursive
    void inorder_traversal_recursive(IntBSTNode* node) const;
    void preorder_traversal_recursive(IntBSTNode* node) const;
    void postorder_traversal_recursive(IntBSTNode* node) const;
    // void level_order_traversal_recursive(IntBSTNode* node) const;

    // Traversal Iterative
    void inorder_traversal_iterative() const;
    // void preorder_traversal_iterative() const;
    // void postorder_traversal_iterative() const;
    // void level_order_traversal_iterative() const;

    // 1.3: Rotations (for later phases)
    IntBSTNode* rotate_left(IntBSTNode* node);
    IntBSTNode* rotate_right(IntBSTNode* node);
    IntBSTNode* rotate_left_right(IntBSTNode* node);
    IntBSTNode* rotate_right_left(IntBSTNode* node);

public:
    // 1.3: Constructor/Destructor
    IntBST() : root(nullptr), node_count(0), recursive(true) {}
    ~IntBST() { clear(); }

    void set_recursive(bool value);

    // Rule of 5; TODO: Learn rule of 5
    IntBST(const IntBST& other);
    IntBST& operator=(const IntBST& other);
    IntBST(IntBST&& other) noexcept;
    IntBST& operator=(IntBST&& other) noexcept;

    // 1.4: Basic Operations
    void insert(int value);
    bool find(int value) const;
    bool remove(int value);
    void clear();
    IntBSTNode* copy() const;

    // 1.5: Traversals
    void inorder_traversal() const;
    void preorder_traversal() const;
    void postorder_traversal() const;
    void level_order_traversal() const;

    // 1.6: Query Operations
    // int get_min() const;
    // int get_max() const;
    // int get_height() const;
    // bool is_balanced() const;
    // bool is_bst() const;
    int size() const;
    bool empty() const;

    // 1.7: Advanced Operations
    int successor(int value) const;
    int predecessor(int value) const;
    // int kth_smallest(int k) const;
    // void range_query(int low, int high) const;

    // 1.8: Rotations (exposed for learning)
    void rotate_left_on_value(int value);
    // void rotate_right_on_value(int value);

    // 1.9: Getters (for learning - will be removed later)
    IntBSTNode* get_root() const;
    int get_node_count() const;

    // 1.10: helpers
    void print_tree() const;
};

#endif
