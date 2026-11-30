#include "CampusCompass.h"

#include <fstream>
#include <limits>
#include <queue>
#include <sstream>
#include <string>
#include <vector>

// number conversion
bool number(const std::string &text, int &value) {
  if (text.empty()) return false;
  long long result = 0;
  for (char c : text) {
    if (c < '0' || c > '9') return false;
    result = result * 10 + c - '0';
    if (result > std::numeric_limits<int>::max()) return false;
  }
  value = static_cast<int>(result);
  return true;
}

// copied from proj1
bool validId(const std::string &id) {
  if (id.size() != 8) return false;
  for (char c : id) {
    if (!std::isdigit(static_cast<unsigned char>(c))) {
      return false;
    }
  }
  return true;
}

// class code verifier
bool validCode(const std::string &code) {
  if (code.size() != 7) return false;
  for (int i = 0; i < 7; ++i) {
    if (i < 3) {
      if (code[i] < 'A' || code[i] > 'Z') return false;
    } else {
      if (code[i] < '0' || code[i] > '9') return false;
    }
  }
  return true;
}

std::vector<std::string> fields(std::string line) {
  if (!line.empty() && line.back() == '\r') line.pop_back();
  std::vector<std::string> result;
  std::istringstream input(line);
  std::string field;
  while (std::getline(input, field, ',')) result.push_back(field);
  return result;
}

int minutes(const std::string &time) {
  auto colon{time.find(':')};
  if (colon == std::string::npos) return -1;
  int hour{0};
  int minute{0};
  if (!number(time.substr(0, colon), hour) || !number(time.substr(colon + 1), minute) ||
      hour > 23 || minute > 59)
    return -1;
  return hour * 60 + minute;
}

bool Graph::contains(int vertex) const {

  return adj.count(vertex) != 0;
}

void Graph::addEdge(int first, int second, int time) {
  adj[first][second] = {time, true};
  adj[second][first] = {time, true};
}

std::string Graph::edgeStatus(int first, int second) const {
  auto vertex = adj.find(first);
  if (vertex == adj.end()) return "DNE";
  auto edge = vertex->second.find(second);
  if (edge == vertex->second.end()) return "DNE";
  return edge->second.open ? "open" : "closed";
}

bool Graph::connected(int first, int second) {
  if (!contains(first) || !contains(second)) return false;
  std::set<int> visited{first};
  std::queue<int> pending;
  pending.push(first);
  while (!pending.empty()) {
    int current = pending.front();
    pending.pop();
    if (current == second) return true;
    for (const auto &[next, edge] : adj.at(current)) {
      if (!edge.open) continue;
      if (visited.count(next) == 0) {
        visited.insert(next);
        pending.push(next);
      }
    }
  }
  return false;
}

// dijistkra's copied from notes

Graph::Paths Graph::shortestPath(int source) const {
  Paths paths;
  for (const auto &v : adj) {
    paths.distance[v.first] = std::numeric_limits<int>::max();
  }

  if (!contains(source)) return paths;

  std::priority_queue<std::pair<long long, int>,
      std::vector<std::pair<long long, int>>,
      std::greater<std::pair<long long, int>>>
      pq;

  paths.distance[source] = 0;
  pq.push({0, source});

  while (!pq.empty()) {
    long long dist = pq.top().first;
    int current = pq.top().second;
    pq.pop();

    if (dist != paths.distance.at(current)) continue;

    for (const auto &[next, edge] : adj.at(current)) {
      if (!edge.open) continue;

      long long newDist = dist + edge.time;
      if (newDist < paths.distance.at(next)) {
        paths.distance[next] = newDist;
        paths.parent[next] = current;
        pq.push({newDist, next});
      }
    }
  }
  return paths;
}
void Graph::toggle(int first, int second) {
  adj.at(first).at(second).open = !adj.at(first).at(second).open;
  adj.at(second).at(first).open = adj.at(first).at(second).open;
}

bool CampusCompass::ParseCSV(const std::string &edgesPath, const std::string &classesPath) {
  std::ifstream edges(edgesPath);
  std::ifstream classes(classesPath);

  if (!edges.is_open() || !classes.is_open()) {
    return false;
  }

  Graph loadedGraph;
  std::map<std::string, Course> loadedCourses;
  std::string line;

  // Read edges
  if (!std::getline(edges, line)) {
    return false;
  }

  while (std::getline(edges, line)) {
    if (line.empty() || line == "\r") {
      continue;
    }

    auto row = fields(line);

    if (row.size() != 5) {
      return false;
    }

    int first;
    int second;
    int time;

    if (!number(row[0], first) || !number(row[1], second) || !number(row[4], time)) {
      return false;
    }

    if (first == second) {
      return false;
    }

    loadedGraph.addEdge(first, second, time);
  }

  // Read courses
  if (!std::getline(classes, line)) {
    return false;
  }

  while (std::getline(classes, line)) {
    if (line.empty() || line == "\r") {
      continue;
    }

    auto row = fields(line);

    if (row.size() != 4) {
      return false;
    }

    if (!validCode(row[0])) {
      return false;
    }

    int location;

    if (!number(row[1], location)) {
      return false;
    }

    if (!loadedGraph.contains(location)) {
      return false;
    }

    int start = minutes(row[2]);
    int end = minutes(row[3]);

    if (start < 0 || end < start) {
      return false;
    }

    if (loadedCourses.count(row[0]) > 0) {
      return false;
    }

    loadedCourses[row[0]] = {location, start, end};
  }

  graph = std::move(loadedGraph);
  courses = std::move(loadedCourses);
  students.clear();

  return true;
}

bool CampusCompass::ParseCommand(const string &command) {
  // do whatever regex you need to parse validity
  // hint: return a boolean for validation when testing. For example:
  bool is_valid = true; // replace with your actual validity checking

  return is_valid;
}
