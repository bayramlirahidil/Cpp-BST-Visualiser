#include<bits/stdc++.h>
#include "BST.h"
#include<SFML/Graphics.hpp>
using namespace std;
int root;
vector<pair<int, pair<int, int>>>nodes;
vector<pair<float, float>>pos;
vector<bool>colors;
void traverse(int node, int val) {
    if (node == -1)
        return;
    colors[node] = true;
    if (val < nodes[node].first)
        traverse(nodes[node].second.first, val);
    else if (val > nodes[node].first)
        traverse(nodes[node].second.second, val);
}
void calculatePositions(int idx, float x, float y, float offset)
{
    if (idx == -1)
        return;
    pos[idx] = {x, y};
    calculatePositions(nodes[idx].second.first, x-offset, y+100, offset/2);
    calculatePositions(nodes[idx].second.second, x+offset, y+100, offset/2);
}
int main()
{
    BST tree;
    tree.insert(10);
    tree.insert(5);
    tree.insert(3);
    tree.insert(4);
    tree.insert(2);
    tree.insert(15);
    tree.insert(7);
    tree.insert(13);
    tree.insert(8);
    tree.insert(17);
    tree.insert(16);
    tree.insert(18);
    sf::RenderWindow window(
        sf::VideoMode({800, 600}),
        "BST Visualiser"
        );
    sf::Font font("C:/Windows/Fonts/arial.ttf");
    string type;
    cin >> type;
    if (type == "Insert" || type == "Delete") {
        long long val;
        cin >> val;
        if (type == "Insert")
            tree.insert(val);
        else if (type == "Delete")
            tree.deleteNode(val);
        while (window.isOpen()) {
            while (const optional event = window.pollEvent()) {
                if (event->is<sf::Event::Closed>()) {
                    window.close();
                }
            }
            window.clear(sf::Color(30, 30, 40));
            nodes = tree.getNodes();
            root = tree.getRoot();
            pos.resize(nodes.size());
            pair<float, float>p = {-1, -1};
            fill(pos.begin(), pos.end(), p);
            if (root != -1)
                calculatePositions(root, 400, 100, 200);
            for (int i = 0; i < (int)(nodes.size()); i++) {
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
    } else if (type == "Search") {
        long long val;
        cin >> val;
        if (!tree.search(val))
            cout << "Element not found!\n";
        else {
            nodes = tree.getNodes();
            pos.resize(nodes.size());
            pair<float, float>p = {-1, -1};
            fill(pos.begin(), pos.end(), p);
            colors.resize(nodes.size());
            fill(colors.begin(), colors.end(), false);
            root = tree.getRoot();
            traverse(root, val);
            while (window.isOpen()) {
                while (const optional event = window.pollEvent()) {
                    if (event->is<sf::Event::Closed>()) {
                        window.close();
                    }
                }
                window.clear(sf::Color(30, 30, 40));
                if (root != -1)
                    calculatePositions(root, 400, 100, 200);
                for (int i = 0; i < (int)(nodes.size()); i++) {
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
        }
    }
}