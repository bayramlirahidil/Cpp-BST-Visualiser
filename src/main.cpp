#include<bits/stdc++.h>
#include "BST.h"
#include<SFML/Graphics.hpp>
using namespace std;
int root;
vector<pair<int, pair<int, int>>>nodes;
vector<pair<float, float>>pos;
vector<bool>colors;
string type;
int val;
bool newoperation = false;
condition_variable cv;
bool operationDone = false;
mutex mtx;
void traverse(int node, int val) {
    if (node == -1)
        return;
    colors[node] = true;
    if (val < nodes[node].first)
        traverse(nodes[node].second.first, val);
    else if (val > nodes[node].first)
        traverse(nodes[node].second.second, val);
}
bool readValue(int &x) {
    if (cin >> x)
        return true;
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Invalid number.\n";
    return false;
}
void calculatePositions(int idx, float x, float y, float offset)
{
    if (idx == -1)
        return;
    pos[idx] = {x, y};
    calculatePositions(nodes[idx].second.first, x-offset, y+100, offset/2);
    calculatePositions(nodes[idx].second.second, x+offset, y+100, offset/2);
}
void input() {
    while (true) {
        cout << "Enter the type of the operation: \n";
        cout << "1. Insert\n";
        cout << "2. Delete\n";
        cout << "3. Search\n";
        cout << "4. Maximum\n";
        cout << "5. Minimum\n";
        cout << "6. Predecessor\n";
        cout << "7. Successor\n";
        cout << "8. Exit\n";
        string Type;
        int Val = 0;
        bool flag = false;
        if (!(cin >> Type))
            Type = "Exit";
        if (Type == "Insert" || Type == "1" || Type == "insert") {
            cout << "Enter the value you want to insert into the tree: \n";
            flag = readValue(Val);
        } else if (Type == "Delete" || Type == "2" || Type == "delete") {
            cout << "Enter the value you want to delete from the tree: \n";
            flag = readValue(Val);
        }
        else if (Type == "Search" || Type == "3" || Type == "search") {
            cout << "Enter the value you want to search for in the tree: \n";
            flag = readValue(Val);
        }
        else if (Type == "Maximum" || Type == "Minimum" || Type == "4" || Type == "5" || Type == "maximum" || Type == "minimum") {
            flag = true;
        }
        else if (Type == "Predecessor" || Type == "predecessor" || Type == "6") {
            cout << "Enter the value: \n";
            flag = readValue(Val);
        }
        else if (Type == "Successor" || Type == "successor" || Type == "7") {
            cout << "Enter the value: \n";
            flag = readValue(Val);
        }
        else if (Type == "Exit" || Type == "8" || Type == "exit") {
            cout << "Bye! \n";
            flag = true;
        }
        if (!flag) {
            cout << "Invalid operation. Try again." << endl;
            continue;
        }
        mtx.lock();
        val = Val;
        type = Type;
        newoperation = flag;
        mtx.unlock();
        if (Type == "Exit" || Type == "exit" || Type == "8") {
            return;
        }
        unique_lock<mutex>lock(mtx);
        cv.wait(lock, [] {return operationDone; });
        operationDone = false;
    }
}
int main()
{
    thread first (input);
    sf::RenderWindow window(
        sf::VideoMode({800, 800}),
        "BST Visualiser"
        );
    BST tree;
    string Type = "";
    int Val;
    bool fl = false;
    sf::Font font("assets/DejaVuSans.ttf");
    while (window.isOpen()) {
        while (const optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }
        window.clear(sf::Color(30, 30, 40));
        mtx.lock();
        fl = newoperation;
        if (newoperation) {
            Type = type;
            Val = val;
            newoperation = false;
        }
        mtx.unlock();
        nodes = tree.getNodes();
        root = tree.getRoot();
        pos.resize(nodes.size());
        pair<float, float>p = {-1, -1};
        fill(pos.begin(), pos.end(), p);
        colors.resize(nodes.size());
        fill(colors.begin(), colors.end(), false);
        if (root != -1)
            calculatePositions(root, 400, 100, 200);
        if (Type == "Insert" || Type == "1" || Type == "insert") {
            tree.insert(Val);
            Type = "";
        }
        if (Type == "Delete" || Type == "2" || Type == "delete") {
            if (!tree.search(Val)) {
                cout << "Element not found!" << endl;
                Type = "";
            }
            else {
                tree.deleteNode(Val);
                Type = "";
            }
        }
        if (Type == "Search" || Type == "3" || Type == "search") {
            if (!tree.search(Val)) {
                cout << "Element not found!" << endl;
                Type = "";
            }
            else
                traverse(root, Val);
        }
        if (Type == "Maximum" || Type == "4" || Type == "maximum") {
            if (root == -1) {
                cout << "Tree is empty!" << endl;
                Type = "";
            }
            else {
                cout << "Maximum element in the tree: " << tree.maximum() << endl;
                Type = "";
            }
        }
        if (Type == "Minimum" || Type == "5" || Type == "minimum") {
            if (root == -1) {
                cout << "Tree is empty!" << endl;
                Type = "";
            }
            else {
                cout << "Minimum element in the tree: " << tree.minimum() << endl;
                Type = "";
            }
        }
        if (Type == "Predecessor" || Type == "predecessor" || Type == "6") {
            if (root == -1) {
                cout << "Tree is empty!" << endl;
                Type = "";
            }
            else if (!tree.search(Val)) {
                cout << "The value does not exist in the tree! \n";
                Type = "";
            }
            else if (tree.minimum() >= Val) {
                cout << "Predecessor does not exist. \n";
                Type = "";
            }
            else {
                cout << tree.predecessor(Val) << "\n";
                Type = "";
            }
        }
        if (Type == "Successor" || Type == "successor" || Type == "7") {
            if (root == -1) {
                cout << "Tree is empty!" << endl;
                Type = "";
            }
            else if (!tree.search(Val)) {
                cout << "The value does not exist in the tree! \n";
                Type = "";
            }
            else if (tree.maximum() <= Val) {
                cout << "Successor does not exist. \n";
                Type = "";
            }
            else {
                cout << tree.successor(Val) << "\n";
                Type = "";
            }
        }
        if (fl) {
            {
                lock_guard<mutex>lock(mtx);
                operationDone = true;
            }
            cv.notify_one();
        }
        if (Type == "Exit" || Type == "8" || Type == "exit") {
            window.close();
        }
        for (int i = 0; i < nodes.size(); i++) {
            if (pos[i].first == -1)
                continue;
            if (nodes[i].second.first != -1) {
                int child = nodes[i].second.first;
                if (pos[child].first != -1) {
                    sf::Vertex line[2];
                    line[0].position = {pos[i].first, pos[i].second};
                    line[1].position = {pos[child].first, pos[child].second};
                    window.draw(line, 2, sf::PrimitiveType::Lines);
                }
            }
            if (nodes[i].second.second != -1) {
                int child = nodes[i].second.second;
                if (pos[child].first != -1) {
                    sf::Vertex line[2];
                    line[0].position = {pos[i].first, pos[i].second};
                    line[1].position = {pos[child].first, pos[child].second};
                    window.draw(line, 2, sf::PrimitiveType::Lines);
                }
            }
            sf::CircleShape circle(30.f);
            if (colors[i])
                circle.setFillColor(sf::Color::Yellow);
            else
                circle.setFillColor(sf::Color::White);
            circle.setOutlineColor(sf::Color::Black);
            circle.setOutlineThickness(3.f);
            circle.setOrigin({30.f, 30.f});
            circle.setPosition({pos[i].first, pos[i].second});
            window.draw(circle);
            sf::Text value(font, to_string(nodes[i].first), 24);
            value.setFillColor(sf::Color::Black);
            sf::FloatRect bounds = value.getLocalBounds();
            value.setOrigin({bounds.position.x + bounds.size.x / 2.f, bounds.position.y + bounds.size.y / 2.f});
            value.setPosition({pos[i].first, pos[i].second});
            window.draw(value);
        }
        window.display();
    }
    if (first.joinable())
        first.detach();
}