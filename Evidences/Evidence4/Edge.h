// Daniel Gómez Guerrero
// A01572201

#pragma once
#include <string>

using namespace std;

struct Edge {
    string source;
    string target;
    int trainDist;
    int carDist;
    int trainTime;
    int carTime;
    Edge() : source(""), target(""), trainDist(0), carDist(0), trainTime(0), carTime(0) {};
    Edge(string s, string t, int td, int cd, int tr, int c) : source(s), target(t), trainDist(td), carDist(cd), trainTime(tr), carTime(c) {};
};