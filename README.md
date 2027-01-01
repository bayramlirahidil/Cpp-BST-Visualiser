# BST Visualiser

ℹ️ A Binary Search Tree (BST) implementation with graphical visualisation, developed using C++ and SFML. The project allows users to perform various BST operations and observe how the tree structure changes through a graphical interface. 

### 🎬 Demo
https://www.youtube.com/watch?v=nGJkSwOSA8M 

### 💡 Motivation
While studying Binary Search Trees, I realised how helpful a visual representation could be in understanding how they work internally. I wanted to build something that would make exploring Binary Search Trees more intuitive and interactive. I hope it can be useful not only to me, but also for others who are learning data structures. 

### 🎮 Supported Operations:
Enter commands in the terminal and watch the tree update in the SFML window. 
1. **Insert** and **Delete** elements while preserving the BST property.
2. **Search** for an element, highlighting the path to it. 
3. Find the **Minimum** and **Maximum**. 
4. Find the **Predecessor** and **Successor** of an element.

### ⚙️ Implementation Details:
1. Written in C++17 with SFML 3.1.0
2. Developed with GCC 13.1.0 (MSYS2)
3. Nodes are stored in a std::vector and linked by integer indices rather than pointers
4. Each node stores its value, parent index, left child index, and right child index.
5. -1 is used as a sentinel value to represent a missing child or parent.
6. The root index is set to -1 when the tree is empty. 

### 🚀 How to Run:
Build with CMake 3.28+ and a C++17 compiler, then run `Cpp-BST-Visualiser`. SFML downloads automatically (Git and internet required). The easiest way is to open the project in CLion. 

Linux users need to install SFML's system packages first.

### 🌱 Future Plans
This project is just beginning! I plan to explore and visualise more data structures over time, creating interactive tools that make concepts easier to understand. My goal is to turn abstract data structures into something you can see, explore, and interact with. 

### 📄 Credits
Uses the DejaVu Sans font. See [`assets/LICENSE.txt`](assets/LICENSE.txt) for its license. 

### 📜 License
The project is licensed under the [MIT License](LICENSE). The bundled DejaVu Sans font has its own license (see Credits). 
