A project focused on implementing and exploring fundamental data structures and algorithms. The project is being developed over time, starting with a Binary Search Tree (BST) implementation. Additional data structures and algorithms will be added in future steps. 

Current implementation: Binary Search Tree
The current version includes a BST implemented in C++.

Supported Operations:
1. Insertion - Insert elements while maintaining the BST property. 
2. Search - Check whether an element exists in the tree. 
3. Find - Return the index of a given element. 
4. Minimum and Maximum - Find the smallest and largest elements. 
5. Predecessor - Find the largest element smaller than a given element. 
6. Successor - Find the smallest element larger than a given element. 
7. Deletion - Remove elements while preserving the BST structure. 

Implementation Details:
1. Implemented in C++17.
2. Nodes are stored in a std::vector. 
3. Node relationships are represented using integer indices rather than pointers.
4. Each node stores its value, parent index, left child index, and right child index.
5. -1 represents a missing child or parent.
6. An empty tree has its root index set to -1. 

