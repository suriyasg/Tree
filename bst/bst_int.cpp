#include "bst_int.h"
#include <cassert>


// -------------------------------------------------------
// |                   Private methods                    |
// -------------------------------------------------------


void IntBST::set_recursive(bool value) {
  this->recursive = value;
}

// 1.0 Private recursive helpers
IntBSTNode* IntBST::insert_recursive(IntBSTNode* node, int value) {
    if (!node) {
        node_count++;
        return new IntBSTNode(value);
    }

    if (value < node->data) {
        node->left = insert_recursive(node->left, value);
        node->left->parent = node;
    } else if (value > node->data) {
        node->right = insert_recursive(node->right, value);
        node->right->parent = node;
    }
    // Equal values - ignore (like std::set)

    return node;
}

IntBSTNode* IntBST::find_recursive(IntBSTNode* node, int value) const {
    if (!node || node->data == value) return node;
    if (value < node->data) return find_recursive(node->left, value);
    return find_recursive(node->right, value);
}

// Remove (with parent pointers)
IntBSTNode* IntBST::remove_recursive(IntBSTNode* node, int value) {
    if (!node) return nullptr;

    if (value < node->data) {
        node->left = remove_recursive(node->left, value);
        if (node->left) node->left->parent = node;
    } else if (value > node->data) {
        node->right = remove_recursive(node->right, value);
        if (node->right) node->right->parent = node;
    } else {
        // Found node to delete
        if (!node->left) {
            IntBSTNode* right_child = node->right;
            if (right_child) right_child->parent = node->parent;
            delete node;
            node_count--;
            return right_child;
        } else if (!node->right) {
            IntBSTNode* left_child = node->left;
            if (left_child) left_child->parent = node->parent;
            delete node;
            node_count--;
            return left_child;
        } else {
            // Two children - find successor
            IntBSTNode* successor = find_min(node->right);
            node->data = successor->data;
            node->right = remove_recursive(node->right, successor->data);
            if (node->right) node->right->parent = node;
        }
    }
    return node;
}

IntBSTNode* IntBST::find_min(IntBSTNode* node) const {
  if(node->left) return find_min(node->left);
  else return node;
}

IntBSTNode* IntBST::find_max(IntBSTNode* node) const {
  if(node->right) return find_max(node->right);
  else return node;
}

// 1.1 copy and clear helpers
void IntBST::destroy_recursive(IntBSTNode* node) {
  // If nothing to delete then return
  if(!node) return;

  // If no children then delete node
  if(!node->left && !node->right) delete node;

  // recursively delete subtrees
  destroy_recursive(node->left);
  destroy_recursive(node->right);
}

IntBSTNode* copy_recursive(IntBSTNode* node) {
  // if nothing to copy return nullptr
  if(!node) return nullptr;

  // if node is there create node and recursively create subtree on that node and return
  IntBSTNode* newNode = new IntBSTNode(node->data);
  IntBSTNode* leftChild = copy_recursive(node->left);
  newNode->left = leftChild;
  if(leftChild) leftChild->parent = newNode;
  IntBSTNode* rightChild = copy_recursive(node->right);
  newNode->right = rightChild;
  if(rightChild) rightChild->parent = newNode;

  // attaching parent is tricky, we can not do it at child level so parent have to attach it... as above...
  // newNode->parent = node->parent; not correct as it will link to tree we want to copy...

  return newNode;

}


// traversals recursive

// TODO: how to add endl? how do we know reached last node? should we count?
void IntBST::inorder_traversal_recursive(IntBSTNode* node) const {
  if(!node) {
    return;
  }
  inorder_traversal_recursive(node->left);
  std::cout << node->data << " ";
  inorder_traversal_recursive(node->right);
};

void IntBST::preorder_traversal_recursive(IntBSTNode* node) const {
  if(!node) {
    return;
  }
  std::cout << node->data << " ";
  inorder_traversal_recursive(node->left);
  inorder_traversal_recursive(node->right);
}

void IntBST::postorder_traversal_recursive(IntBSTNode* node) const {
  if(!node) {
    return;
  }
  inorder_traversal_recursive(node->left);
  inorder_traversal_recursive(node->right);
  std::cout << node->data << " ";
};


// void level_order_traversal_recursive(IntBSTNode* node) const;

// Traversals Iterative
void IntBST::inorder_traversal_iterative() const {
    std::stack<IntBSTNode*> stack;
    IntBSTNode* current = root;

    while (current || !stack.empty()) {
        while (current) {
            stack.push(current);
            current = current->left;
        }
        current = stack.top();
        stack.pop();
        std::cout << current->data << " ";
        current = current->right;
    }
    std::cout << std::endl;
}

// void preorder_traversal_iterative() const;
// void postorder_traversal_iterative() const;
// void level_order_traversal_iterative() const;


// 1.2: Rotations (for later phases)
//   |
//   x
// /   \
// a    y
//    /   \
//   b     c

IntBSTNode* IntBST::rotate_left(IntBSTNode* x) {
  // if there is no right child we can't do anything
  if (!x || !x->right) return x;

  IntBSTNode* y = x->right;

  // update link between y,b
  x->right = y->left;
  // update b's parent pointer to x
  if (y->left) y->left->parent = x;

  // Update link between x,y
  y->parent = x->parent;
  y->left = x;
  x->parent = y;

  // update link between x's parent and x
  // Update root if needed
  if (!y->parent) root = y;
  else{
    if(y->parent->left == x) {
      y->parent->left = y;
    }
    else {
      y->parent->right = y;
    }
  };

  return y;
}


//        y
//      /   \
//     x      c
//   /   \
//  a      b
IntBSTNode* IntBST::rotate_right(IntBSTNode* y) {
    if (!y || !y->left) return y;

    IntBSTNode* x = y->left;

    // update b's link
    y->left = x->right;
    if (x->right) x->right->parent = y;

    // update x,y links
    x->parent = y->parent;
    x->right = y;
    y->parent = x;

    if (!x->parent) root = x;
    else {
      if(x->parent->left == y) {
        x->parent->left = x;
      }
      else{
        x->parent->right = x;
      }
    }

    return x;
}

//  Left-Right (LR) rotation
//   Y (Unbalanced)                            Y                              Z
//  /                                         /                              / \
// X     -- 1. Left Rotate(Y.left = X) -->   Z     -- 2. Right Rotate(Y) -> X   Y
//  \                                       /
//   Z                                     X
IntBSTNode* IntBST::rotate_left_right(IntBSTNode* y) {
  if(y->left && y->left->right) {
    this->rotate_left(y->left);
    return this->rotate_right(y);
  }
  // rotation not performed same root (i.e root of subtree given)
  return y;
}


//  Right-Left (RL) rotation
//   X (Unbalanced)                          X                              Z
//    \                                       \                            / \
//     Y -- 1. Right Rotate(X.right = Y) -->   Z  -- 2. Left Rotate(X) -> X   Y
//    /                                         \
//   Z                                           Y
IntBSTNode* IntBST::rotate_right_left(IntBSTNode* x) {
  if(x->right && x->right->left) {
    this->rotate_right(x->right);
    return this->rotate_left(x);
  }
  // rotation not performed same root (i.e root of subtree given)
  return x;
}


// -------------------------------------------------------
// |                   Public methods                     |
// -------------------------------------------------------


// 1.4: Basic Operations
void IntBST::insert(int value) {
  this->insert_recursive(root, value);
}


bool  IntBST::find(int value) const {
  IntBSTNode* node = this->find_recursive(root, value);
  if(!node) return false;
  return true;
}


bool IntBST::remove(int value) {
  // TODO: free memory?
  IntBSTNode* node = this->remove_recursive(root, value);
  if(!node) return false;
  return true;
}


// If i use while loop do I need another datastructure to track the nodes? is there any other way?
void IntBST::clear() {
  this->destroy_recursive(root);
}


IntBSTNode* IntBST::copy() const {
  return this->copy_recursive(root);
}


// 1.5: Traversals
// TODO: implement iterative versions and update this
void IntBST::inorder_traversal() const {
  if (recursive) {
    IntBST::inorder_traversal_recursive(root);
    std::cout << std::endl;
  }
}

void IntBST::preorder_traversal() const {
  if(recursive) {
    IntBST::preorder_traversal_recursive(root);
    std::cout << std::endl;
  }
}

void IntBST::postorder_traversal() const{
  if (recursive) {
    IntBST::postorder_traversal_recursive(root);
    std::cout << std::endl;
  }
}

// void level_order_traversal() const;


// 1.6: Query Operations
// int get_min() const;
// int get_max() const;
// int get_height() const;
// bool is_balanced() const;
// bool is_bst() const;


int IntBST::size() const { return node_count; }


bool IntBST::empty() const { return node_count == 0; }


// 1.7: Advanced Operations
int IntBST::successor(int value) const {
  // first find node x
  IntBSTNode* x = IntBST::find_recursive(root, value);

  // if node x has right subtree then successor is maximum in that subtree
  if (x->right) {
    IntBSTNode* successorNode = find_min(x->right);
    return successorNode->data;
  }

  // if node x don't have right sub tree (may or may not have successor (if biggest node))
  IntBSTNode* y = x->parent;
  while (y != nullptr && x == y->right) {
    x = y;
    y = y->parent;
  }
  return x->data;
}


int IntBST::predecessor(int value) const {
  // first find node x
  IntBSTNode* x = IntBST::find_recursive(root, value);

  // if node x has left subtree then predecessor is minimum in that subtree
  if (x->left) {
    IntBSTNode* successorNode = find_max(x->left);
    return successorNode->data;
  }

  // if node x don't have left sub tree (it may or may not have predecessor (if smallest node))
  IntBSTNode* y = x->parent;
  while (y != nullptr && x == y->left) {
    x = y;
    y = y->parent;
  }
  return x->data;
}


// int kth_smallest(int k) const;
// void range_query(int low, int high) const;



// 1.8: Rotations on specific values (public interface)
// 1.8: Rotations (exposed for learning)
void IntBST::rotate_left_on_value(int value) {
    IntBSTNode* node = find_recursive(root, value);
    // TODO: Did I write it or AI wrote it? why did I write this way?
    if (node && node->right) {
        if (node->parent) {
            if (node->parent->left == node) {
              node->parent->left = rotate_left(node);
            }
            else {
              node->parent->right = rotate_left(node);
            }
        } else {
            root = rotate_left(node);
        }
    }
}


// void rotate_right_on_value(int value);


// 1.9: Getters (for learning - will be removed later)
IntBSTNode* IntBST::get_root() const { return root; }


int IntBST::get_node_count() const { return node_count; }


// 1.10: Helpers
void IntBST::print_tree() const {
    if (!root) return;

    std::queue<IntBSTNode*> q;
    q.push(root);
    int level = 0;

    while (!q.empty()) {
        int level_size = q.size();
        std::cout << "Level " << level++ << ": ";

        for (int i = 0; i < level_size; i++) {
            IntBSTNode* node = q.front();
            q.pop();

            if (node) {
                std::cout << node->data << " ";
                q.push(node->left);
                q.push(node->right);
            } else {
                std::cout << "null ";
            }
        }
        std::cout << std::endl;
    }
}
