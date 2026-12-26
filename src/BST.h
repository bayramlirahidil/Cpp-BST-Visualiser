#ifndef BST_H
#define BST_H
#include<bits/stdc++.h>
using namespace std;
class BST{
    struct Node{
        int val, par, left, right;
    };
    private:
        int root = -1;
        vector<Node>v;
        int insert(int x, int idx, int lst);
        bool search(int x, int idx);
        int find(int x, int idx);
        pair<int, int> getPredecessor(int idx);
        pair<int, int> getSuccessor(int idx);
        void _delete(int x);
    public:
        vector<pair<int, pair<int, int>>>getNodes();
        int getRoot();
        void insert(int x);
        bool search(int x);
        int find(int x);
        int minimum();
        int maximum();
        int predecessor(int x);
        int successor(int x);
        void deleteNode(int x);
};
#endif