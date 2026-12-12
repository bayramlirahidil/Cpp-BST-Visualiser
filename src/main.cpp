#include<bits/stdc++.h>
#include "BST.h"
using namespace std;
int main()
{
    BST b1;
    b1.insert(50);
    b1.insert(30);
    b1.insert(70);
    b1.insert(20);
    b1.insert(40);
    b1.insert(60);
    b1.insert(80);
    cout << b1.search(20) << "\n";
    cout << b1.search(90) << "\n";
    b1.deleteNode(60);
    b1.deleteNode(100);
    cout << b1.minimum() << ' ' << b1.maximum() << "\n";
    cout << b1.predecessor(50) << "\n";
    cout << b1.successor(50) << "\n";
    cout << b1.predecessor(30) << "\n";
    cout << b1.successor(30) << "\n";
    cout << b1.predecessor(80) << "\n";
    cout << b1.successor(80) << "\n";
}