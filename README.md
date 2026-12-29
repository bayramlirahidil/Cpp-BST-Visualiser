# BST Visualiser

ℹ️ A Binary Search Tree (BST) implementation with graphical visualisation, developed using C++ and SFML. The project allows users to perform various BST operations and observe how the tree structure changes through a graphical interface. 

### 🎬 Demo
https://www.youtube.com/watch?v=nGJkSwOSA8M 

### 💡 Motivation
While studying Binary Search Trees, I realised how helpful a visual representation could be in understanding how they work internally. I wanted to build something that would make exploring Binary Search Tree more intuitive and interactive. I hope it can be useful not only to me, but also for others who are learning data structures. 

### 🎮 Supported Operations:
1. Insertion - Insert elements while maintaining the BST property. 
2. Search - Check whether an element exists in the tree. 
3. Find - Return the index of a given element. 
4. Minimum and Maximum - Find the smallest and largest elements. 
5. Predecessor - Find the largest element smaller than a given element. 
6. Successor - Find the smallest element larger than a given element. 
7. Deletion - Remove elements while preserving the BST structure. 
8. Graphical visualisation - Display the BST structure using SFML.
9. Highlight nodes during search operations.
10. Interact with tree through terminal commands. 

### ⚙️ Implementation Details:
1. Implemented in C++17.
2. Compiler - GCC 13.1.0 (MSYS2)
3. Graphics Library - SFML 3.1.0
4. Nodes are stored in a std::vector. 
5. Node relationships are represented using integer indices rather than pointers.
6. Each node stores its value, parent index, left child index, and right child index.
7. -1 is used as a sentinel value to represent a missing child or parent.
8. The root index is set to -1 when the tree is empty. 

### 🚀 How to Run:
1. Clone the repository.
2. Make sure CMake, a compatible C++17 compiler, and SFML 3.1.0 are installed.
3. Configure the project using CMake.
4. Build the project.
5. Run the generated executable.

### 🌱 Future Plans
This project is just beginning! I plan to explore and visualise more data structures over time, creating interactive tools that make concepts easier to understand. My goal is to turn abstract data structures into something you can see, explore, and interact with. 
