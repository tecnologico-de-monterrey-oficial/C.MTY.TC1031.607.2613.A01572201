// Daniel Gómez Guerrero
// A01572201

#pragma once
#include <string>

using namespace std;

struct Edge {
    string source;
    string target;
    int weight;
    int trainTime;
    int carTime;
    Edge() : source(""), target(""), weight(0), trainTime(0), carTime(0) {};
    Edge(string s, string t, int w, int tr, int c) : source(s), target(t), weight(w), trainTime(tr), carTime(c) {};
};