#include "BST.h"
vector<pair<int, pair<int, int>>>all;
int BST::insert(int x, int idx, int lst)
{
    if(idx == -1)
    {
        Node nw;
        nw.val = x;
        nw.par = lst;
        nw.left = -1;
        nw.right = -1;
        v.push_back(nw);
        return v.size() - 1;
    }
    else
    {
        if(x > v[idx].val)
            v[idx].right = insert(x, v[idx].right, idx);
        else    if(x < v[idx].val)
            v[idx].left = insert(x, v[idx].left, idx);
        return idx;
    }
}
bool BST::search(int x, int idx)
{
    if(idx < 0 || idx >= (int)v.size())
        return false;
    else    if(x < v[idx].val)
        return search(x, v[idx].left);
    else    if(x > v[idx].val)
        return search(x, v[idx].right);
    else
        return true;
}
vector<pair<int, pair<int, int>>> BST::getNodes()
{
    vector<pair<int, pair<int, int>>>all;
    for (auto u : v)
        all.push_back({u.val, {u.left, u.right}});
    return all;
}
int BST::getRoot()
{
    return root;
}
int BST::find(int x, int idx)
{
    if(idx < 0 || idx >= (int)(v.size()))
        throw runtime_error("Element not found!");
    if(x < v[idx].val)
        return find(x, v[idx].left);
    else    if(x > v[idx].val)
        return find(x, v[idx].right);
    else
        return idx;
}
pair<int, int> BST::getPredecessor(int idx)
{
    if(idx < 0 || idx >= (int)(v.size()))
        throw out_of_range("Invalid node index!");
    else{
        if(v[idx].left == -1)
        {
            int par = v[idx].par;
            int x = idx;
            while(par != -1)
            {
                if(v[par].right == x)
                    return {par, v[par].par};
                x = par;
                par = v[x].par;
            }
            throw runtime_error("Predecessor does not exist.");
        }
        int scr = v[idx].left;
        int par = idx;
        while(v[scr].right != -1)
        {
            par = scr;
            scr = v[scr].right;
        }
        pair<int, int>p = {scr, par};
        return p;
    }
}
pair<int, int> BST::getSuccessor(int idx)
{
    if(idx < 0 || idx >= (int)(v.size()))
        throw out_of_range("Invalid node index!");
    else{
        if(v[idx].right == -1)
        {
            int par = v[idx].par;
            int x = idx;
            while(par != -1)
            {
                if(v[par].left == x)
                    return {par, v[par].par};
                x = par;
                par = v[x].par;
            }
            throw runtime_error("Successor does not exist.");
        }
        int scr = v[idx].right;
        int par = idx;
        while(v[scr].left != -1)
        {
            par = scr;
            scr = v[scr].left;
        }
        pair<int, int>p = {scr, par};
        return p;
    }
}
void BST::_delete(int x)
{
    if(!search(x, root))
        throw runtime_error("Element does not exist.");
    else
    {
        int idx = find(x, root);
        if(idx == root)
        {
            if(v[idx].left == -1 && v[idx].right == -1)
                root = -1;
            else    if(v[idx].left == -1 && v[idx].right != -1){
                v[v[idx].right].par = -1;
                root = v[idx].right;
            }
            else    if(v[idx].left != -1 && v[idx].right == -1){
                v[v[idx].left].par = -1;
                root = v[idx].left;
            }
            else    if(v[idx].left != -1 && v[idx].right != -1)
            {
                pair<int, int>p = getSuccessor(idx);
                if(v[idx].right == p.first)
                {
                    v[p.first].left = v[root].left;
                    v[v[idx].left].par = p.first;
                    v[p.first].par = -1;
                    root = p.first;
                }
                else
                {
                    v[p.second].left = v[p.first].right;
                    if(v[p.first].right != -1)
                        v[v[p.first].right].par = p.second;
                    v[p.first].left = v[root].left;
                    v[p.first].right = v[idx].right;
                    v[v[idx].right].par = p.first;
                    v[v[idx].left].par = p.first;
                    v[p.first].par = -1;
                    root = p.first;
                }
            }
        }
        else if(v[idx].left == -1 && v[idx].right == -1)
        {
            int par = v[idx].par;
            if(par != -1)
            {
                if(v[par].left == idx)
                    v[par].left = -1;
                if(v[par].right == idx)
                    v[par].right = -1;
            }
        }
        else    if(v[idx].left == -1)
        {
            int par = v[idx].par;
            if(par != -1)
            {
                if(v[par].left == idx){
                    v[par].left = v[idx].right;
                    v[v[idx].right].par = par;
                }
                else    if(v[par].right == idx){
                    v[par].right = v[idx].right;
                    v[v[idx].right].par = par;
                }
            }
        }
        else    if(v[idx].right == -1)
        {
            int par = v[idx].par;
            if(par != -1)
            {
                if(v[par].left == idx){
                    v[par].left = v[idx].left;
                    v[v[idx].left].par = par;
                }
                else    if(v[par].right == idx){
                    v[par].right = v[idx].left;
                    v[v[idx].left].par = par;
                }
            }
        }
        else
        {
            int par = v[idx].par;
            pair<int, int>p = getSuccessor(idx);
            if(v[idx].right != p.first)
            {
                if(v[par].left == idx){
                    v[par].left = p.first;
                    v[p.second].left = v[p.first].right;
                    if(v[p.first].right != -1)
                        v[v[p.first].right].par = p.second;
                    v[p.first].right = v[idx].right;
                    v[p.first].left = v[idx].left;
                    v[v[idx].left].par = p.first;
                    v[v[idx].right].par = p.first;
                    v[p.first].par = par;
                }
                else    if(v[par].right == idx){
                    v[par].right = p.first;
                    v[p.second].left = v[p.first].right;
                    if(v[p.first].right != -1)
                        v[v[p.first].right].par = p.second;
                    v[p.first].left = v[idx].left;
                    v[p.first].right = v[idx].right;
                    v[v[idx].right].par = p.first;
                    v[v[idx].left].par = p.first;
                    v[p.first].par = par;
                }
            }
            else
            {
                if(v[par].left == idx)
                {
                    v[par].left = p.first;
                    v[p.first].par = par;
                    v[p.first].left = v[idx].left;
                    v[v[idx].left].par = p.first;
                }
                else    if(v[par].right == idx)
                {
                    v[par].right = p.first;
                    v[p.first].par = par;
                    v[p.first].left = v[idx].left;
                    v[v[idx].left].par = p.first;
                }
            }
        }
    }
}
void BST::insert(int x)
{
    root = insert(x, root, -1);
}
bool BST::search(int x)
{
    return search(x, root);
}
int BST::find(int x)
{
    return find(x, root);
}
int BST::minimum()
{
    int x = root;
    if(x == -1)
        throw runtime_error("Cannot find minimum: BST is empty!");
    while(v[x].left != -1)
        x = v[x].left;
    return v[x].val;
}
int BST::maximum()
{
    int x = root;
    if(x == -1)
        throw runtime_error("Cannot find maximum: BST is empty!");
    while(v[x].right != -1)
        x = v[x].right;
    return v[x].val;
}
int BST::predecessor(int x)
{
    int idx = find(x);
    pair<int, int>p = getPredecessor(idx);
    return v[p.first].val;
}
int BST::successor(int x)
{
    int idx = find(x);
    pair<int, int>p = getSuccessor(idx);
    return v[p.first].val;
}
void BST::deleteNode(int x)
{
    _delete(x);
}
