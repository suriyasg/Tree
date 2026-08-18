#include "bst_int.h"
#include <iostream>

int main() {
    // ==========================================
    // WAY 1: Stack allocation (RECOMMENDED)
    // ==========================================
    std::cout << "=== Stack Allocation ===\n";
    IntBST tree1;  // No 'new' needed!

    tree1.insert(50);
    tree1.insert(30);
    tree1.insert(70);

    std::cout << "Tree1 size: " << tree1.size() << std::endl;
    std::cout << "Tree1 empty? " << (tree1.empty() ? "Yes" : "No") << std::endl;
    // tree1 automatically destroyed at end of scope

    // ==========================================
    // WAY 2: Heap allocation with raw pointer
    // ==========================================
    std::cout << "\n=== Heap Allocation (Raw Pointer) ===\n";
    IntBST* tree2 = new IntBST();  // 'new' returns pointer

    tree2->insert(10);  // Use -> instead of .
    tree2->insert(20);
    tree2->insert(30);

    std::cout << "Tree2 size: " << tree2->size() << std::endl;

    delete tree2;  // MUST delete! Otherwise memory leak

    // ==========================================
    // WAY 3: Smart pointer (Modern C++)
    // ==========================================
    std::cout << "\n=== Smart Pointer ===\n";
    #include <memory>  // Put this at top
    std::unique_ptr<IntBST> tree3 = std::make_unique<IntBST>();

    tree3->insert(100);
    tree3->insert(200);
    tree3->insert(300);

    std::cout << "Tree3 size: " << tree3->size() << std::endl;
    // Automatically deleted when tree3 goes out of scope

    // ==========================================
    // WAY 4: Multiple trees
    // ==========================================
    std::cout << "\n=== Multiple Trees ===\n";
    IntBST tree4;
    IntBST tree5;  // Creates separate tree

    tree4.insert(1);
    tree4.insert(2);
    tree5.insert(3);
    tree5.insert(4);

    std::cout << "Tree4 size: " << tree4.size() << std::endl;
    std::cout << "Tree5 size: " << tree5.size() << std::endl;

    return 0;
}
