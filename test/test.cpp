#include <catch2/catch_test_macros.hpp>
#include <fsteam>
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

static void loadFixture(CampusCompass &campus) {}

TEST_CASE("Five incorrect commands") {
  CampusCompass compass;
  loadFixture(campus);
}
TEST_CASE("Three edge cases") {

  CampusCompass compass;
  loadFixture(campus);
}
TEST_CASE("Four student schedule commands") {

  CampusCompass compass;
  loadFixture(campus);
}
TEST_CASE("Shortest route becomes unreachable after closure") {

  CampusCompass compass;
  loadFixture(campus);
}
