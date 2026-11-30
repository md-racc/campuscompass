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

int Graph::zoneCost(int address, const std::vector<int> &destinations) const {
  Paths paths = shortestPath(address);
  std::set<int> all;
  all.insert(address);
  for (int dest : destinations) {
    if (paths.distance.at(dest) == std::numeric_limits<int>::max()) continue;
    int curr = dest;
    while (curr != address) {
      all.insert(curr);
      curr = paths.parent.at(curr);
    }
  }

  // prim
  std::vector<std::pair<int, int>> candidates;
  std::set<int> visited;
  candidates.push_back({0, address});
  int total = 0;

  while (!candidates.empty()) {
    std::size_t minIndex = 0;
    for (std::size_t i = 1; i < candidates.size(); i++) {
      if (candidates[i] < candidates[minIndex]) {
        minIndex = i;
      }
    }
    int cost = candidates[minIndex].first;
    int curr = candidates[minIndex].second;
    candidates.erase(candidates.begin() + minIndex);
    if (visited.count(curr)) continue;
    visited.insert(curr);
    total += cost;
    for (const auto &neighbor : adj.at(curr)) {
      int next = neighbor.first;
      const Edge &edge = neighbor.second;

      if (edge.open && all.count(next) && !visited.count(next)) {
        candidates.push_back({edge.time, next});
      }
    }
  }

  return total;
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

bool CampusCompass::ParseCommand(const string &command, std::ostream &output) {
  std::istringstream input(command);
  std::string operation;
  input >> operation;

  std::vector<std::string> args;
  std::string token;
  if (operation != "insert") {
    while (input >> token) {
      args.push_back(token);
    }
  }
  if (operation == "insert") {
    input >> std::ws;
    if (input.get() != '"') {
      output << "unsuccessful\n";
      return false;
    }

    std::string name;
    if (!std::getline(input, name, '"') || name.empty()) {
      output << "unsuccessful\n";
      return false;
    }

    for (char c : name) {
      if (c == ' ') continue;
      if (!(c >= 'A' && c <= 'Z') && !(c >= 'a' && c <= 'z')) {
        output << "unsuccessful\n";
        return false;
      }
    }
    while (input >> token) {
      args.push_back(token);
    }
    if (args.size() < 3) {
      output << "unsuccessful\n";
      return false;
    }
    string id = args[0];
    int address;
    int count;

    if (!validId(id) || students.count(id)) {
      output << "unsuccessful\n";
      return false;
    }
    if (!number(args[1], address) || !graph.contains(address)) {
      output << "unsuccessful\n";
      return false;
    }
    if (!number(args[2], count) || count < 1 || count > 6) {
      output << "unsuccessful\n";
      return false;
    }
    if (args.size() != static_cast<std::size_t>(count + 3)) {
      output << "unsuccessful\n";
      return false;
    }

    std::set<std::string> enrolled;
    for (std::size_t i = 3; i < args.size(); i++) {
      string code = args[i];

      if (!courses.count(code) || enrolled.count(code)) {
        output << "unsuccessful\n";
        return false;
      }
      enrolled.insert(code);
    }

    students[id] = {name, address, enrolled};
    output << "successful\n";
    return true;
  } else if (operation == "remove") {
    if (args.size() != 1) {
      output << "unsuccessful\n";
      return false;
    }
    string id = args[0];
    if (!students.erase(id)) {
      output << "unsuccessful\n";
      return false;
    }
    output << "successful\n";
    return true;
  } else if (operation == "dropClass") {
    if (args.size() != 2) {
      output << "unsuccessful\n";
      return false;
    }
    string id = args[0];
    string code = args[1];
    if (!students.count(id)) {
      output << "unsuccessful\n";
      return false;
    }
    Student &student = students.at(id);
    if (!student.classes.erase(code)) {
      output << "unsuccessful\n";
      return false;
    }
    if (student.classes.empty()) {
      students.erase(id);
    }
    output << "successful\n";
    return true;
  } else if (operation == "replaceClass") {
    if (args.size() != 3) {
      output << "unsuccessful\n";
      return false;
    }
    string id = args[0];
    string oldClass = args[1];
    string newClass = args[2];
    if (!students.count(id)) {
      output << "unsuccessful\n";
      return false;
    }
    Student &student = students.at(id);

    if (!student.classes.count(oldClass) || !courses.count(newClass) ||
        student.classes.count(newClass)) {
      output << "unsuccessful\n";
      return false;
    }
    student.classes.insert(newClass);
    student.classes.erase(oldClass);
    output << "successful\n";
    return true;
  } else if (operation == "removeClass") {
    if (args.size() != 1) {
      output << "unsuccessful\n";
      return false;
    }
    string code = args[0];
    int removed = 0;
    std::vector<std::string> emptyStudents;
    for (auto &entry : students) {
      Student &current = entry.second;

      if (current.classes.erase(code)) {
        removed++;
      }
      if (current.classes.empty()) {
        emptyStudents.push_back(entry.first);
      }
    }
    for (const string &id : emptyStudents) {
      students.erase(id);
    }
    if (removed == 0) {
      output << "unsuccessful\n";
      return false;
    }
    output << removed << '\n';
    return true;

  } else if (operation == "toggleEdgesClosure") {
    int count;
    if (args.empty() || !number(args[0], count) || count < 1) {
      output << "unsuccessful\n";
      return false;
    }
    if (args.size() - 1 != 2 * static_cast<std::size_t>(count)) {
      output << "unsuccessful\n";
      return false;
    }
    std::vector<std::pair<int, int>> edges;

    for (std::size_t i = 1; i < args.size(); i += 2) {
      int first;
      int second;

      if (!number(args[i], first) || !number(args[i + 1], second)) {
        output << "unsuccessful\n";
        return false;
      }

      if (graph.edgeStatus(first, second) == "DNE") {
        output << "unsuccessful\n";
        return false;
      }

      edges.push_back({first, second});
    }
    for (const auto &edge : edges) {
      graph.toggle(edge.first, edge.second);
    }

    output << "successful\n";
    return true;

  } else if (operation == "checkEdgeStatus") {

    if (args.size() != 2) {
      output << "unsuccessful\n";
      return false;
    }
    int first, second;
    if (!number(args[0], first) || !number(args[1], second)) {
      output << "unsuccessful\n";
      return false;
    }
    output << graph.edgeStatus(first, second) << '\n';
    return true;
  } else if (operation == "isConnected") {
    if (args.size() != 2) {
      output << "unsuccessful\n";
      return false;
    }
    int first, second;
    if (!number(args[0], first) || !number(args[1], second)) {
      output << "unsuccessful\n";
      return false;
    }
    if (graph.connected(first, second)) {
      output << "successful\n";
      return true;
    }
    output << "unsuccessful\n";
    return false;

  } else if (operation == "printShortestEdges") {
    if (args.size() != 1) {
      output << "unsuccessful\n";
      return false;
    }
    string id = args[0];
    if (!students.count(id)) {
      output << "unsuccessful\n";
      return false;
    }
    const Student &student = students.at(id);
    auto paths = graph.shortestPath(student.address);
    output << "Time For Shortest Edges: " << student.name << '\n';

    for (const auto &code : student.classes) {
      int location = courses.at(code).location;
      long long time = paths.distance.at(location);
      if (time == std::numeric_limits<int>::max()) {
        time = -1;
      }
      output << code << ": " << time << '\n';
    }
    return true;
  } else if (operation == "printStudentZone") {
    if (args.size() != 1) {
      output << "unsuccessful\n";
      return false;
    }
    string id = args[0];
    if (!students.count(id)) {
      output << "unsuccessful\n";
      return false;
    }
    const Student &student = students.at(id);
    std::vector<int> destinations;
    for (const auto &code : student.classes) {
      int location = courses.at(code).location;
      destinations.push_back(location);
    }
    long long cost = graph.zoneCost(student.address, destinations);
    output << "Student Zone Cost For " << student.name << ": " << cost << '\n';
    return true;
  } else if (operation == "verifySchedule") {

    if (args.size() != 1) {
      output << "unsuccessful\n";
      return false;
    }
    string id = args[0];
    if (!students.count(id)) {
      output << "unsuccessful\n";
      return false;
    }
    const Student &student = students.at(id);
    if (student.classes.size() < 2) {
      output << "unsuccessful\n";
      return false;
    }
    std::vector<std::string> ordered;

    for (const auto &code : student.classes) {
      ordered.push_back(code);
    }
    for (std::size_t i = 1; i < ordered.size(); i++) {
      string currentCode = ordered[i];
      int currentStart = courses.at(currentCode).start;
      std::size_t position = i;

      while (position > 0) {
        int prevStart = courses.at(ordered[position - 1]).start;
        if (prevStart <= currentStart) {
          break;
        }
        ordered[position] = ordered[position - 1];
        position--;
      }
      ordered[position] = currentCode;
    }
    output << "Schedule Check for " << student.name << ":\n";
    for (std::size_t i = 1; i < ordered.size(); i++) {
      const Course &previous = courses.at(ordered[i - 1]);
      const Course &next = courses.at(ordered[i]);
      auto paths = graph.shortestPath(previous.location);
      long long travel = paths.distance.at(next.location);
      int available = next.start - previous.end;
      output << ordered[i - 1] << " - " << ordered[i] << ": ";

      if (travel == std::numeric_limits<int>::max() || travel > available) {
        output << "unsuccessful\n";
      } else {
        output << "successful\n";
      }
    }
    return true;
  } else {
    output << "unsuccessful\n";
    return false;
  }
}
