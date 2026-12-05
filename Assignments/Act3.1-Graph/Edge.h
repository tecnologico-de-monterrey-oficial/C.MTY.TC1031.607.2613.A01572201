// Daniel Gómez Guerrero
// A01572201

#pragma once
#include <string>

using namespace std;

struct Edge {
    string source;
    string target;
    int weight;
    Edge() : source(""), target(""), weight(0) {};
    Edge(string s, string t, int w) : source(s), target(t), weight(w) {};
};