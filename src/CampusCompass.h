#pragma once
#include <map>
#include <ostream>
#include <set>
#include <string>
#include <vector>

using namespace std;

class Graph {
public:
  struct Edge {
    int time;
    bool open;
  };
  struct Paths {
    std::map<int, int> distance;
    std::map<int, int> parent;
  };

  std::string edgeStatus(int first, int second) const;
  bool contains(int vertex) const;
  void addEdge(int first, int second, int time);
  bool connected(int first, int second);
  void toggle(int first, int second);
  Paths shortestPath(int source) const;
  int zoneCost(int address, const std::vector<int> &destinations) const;

private:
  std::map<int, std::map<int, Edge>> adj;
};

class CampusCompass {
private:
  Graph graph;

  struct Course {
    int location;
    int start;
    int end;
  };

  struct Student {
    std::string name;
    int address;
    std::set<std::string> classes;
  };

  std::map<std::string, Course> courses;
  std::map<std::string, Student> students;

public:
  // Think about what helper functions you will need in the algorithm
  CampusCompass() = default;
  bool ParseCSV(const string &edges_filepath, const string &classes_filepath);
  bool ParseCommand(const string &command, std::ostream &output);
};
