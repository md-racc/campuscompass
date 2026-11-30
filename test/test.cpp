#include <catch2/catch_test_macros.hpp>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

// change if you choose to use a different header name
#include "CampusCompass.h"

// parsecommand helper for ltr
static std::string run(CampusCompass &campus, const std::string &command) {
  std::ostringstream output;
  campus.ParseCommand(command, output);
  return output.str();
}

TEST_CASE("Five incorrect commands") {
  CampusCompass campus;
  REQUIRE(campus.ParseCSV("data/edges.csv", "data/classes.csv"));

  for (const auto &command : {"hello 4",
           "insert \"Srin4v\" 28491736 1 1 COP3530",
           "insert \"Nikhil\" 73921 1 1 COP3530",
           "insert \"Surya\" 57381294 1 2 COP3530",
           "insert \"Sam\" 81732649 1 1 cop3530"}) {
    CHECK(run(campus, command) == "unsuccessful\n");
  }
}

TEST_CASE("Three edge cases") {

  CampusCompass campus;
  REQUIRE(campus.ParseCSV("data/edges.csv", "data/classes.csv"));

  CHECK(run(campus, "remove 38271945") == "unsuccessful\n");
  CHECK(run(campus, "checkEdgeStatus 1 5") == "DNE\n");
  CHECK(run(campus, "isConnected 1 1") == "successful\n");
}

TEST_CASE("Four student schedule commands") {

  CampusCompass campus;
  REQUIRE(campus.ParseCSV("data/edges.csv", "data/classes.csv"));
  REQUIRE(run(campus, "insert \"Vishnu\" 48291735 1 2 COP3530 MAC2311") == "successful\n");
  REQUIRE(run(campus, "insert \"Nikhil\" 73926184 1 1 MAC2311") == "successful\n");

  CHECK(run(campus, "replaceClass 48291735 MAC2311 PHY2048") == "successful\n");
  CHECK(run(campus, "dropClass 48291735 PHY2048") == "successful\n");
  CHECK(run(campus, "removeClass COP3530") == "1\n");
  CHECK(run(campus, "remove 73926184") == "successful\n");
}

TEST_CASE("Shortest route becomes unreachable after closure") {

  CampusCompass campus;
  REQUIRE(campus.ParseCSV("data/edges.csv", "data/classes.csv"));
  REQUIRE(run(campus, "insert \"Srinav\" 62918473 49 1 PHY2048") == "successful\n");

  CHECK(run(campus, "printShortestEdges 62918473") ==
        "Time For Shortest Edges: Srinav\nPHY2048: 1\n");

  REQUIRE(run(campus, "toggleEdgesClosure 1 49 56") == "successful\n");

  CHECK(run(campus, "printShortestEdges 62918473") ==
        "Time For Shortest Edges: Srinav\nPHY2048: -1\n");
}
