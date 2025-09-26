#include "confini/Confini.h"
#include <iostream>
#include <stdexcept>
#include <string>

void run_test(const std::string &test_name, bool result) {
  std::cout << "Running test: " << test_name << " ... ";
  if (result) {
    std::cout << "[PASSED]\n";
  } else {
    std::cout << "[FAILED]\n";
  }
}

int main() {
  try {
    Confini::Confini conf("app.ini");

    std::cout << "--- Testing INI Parser ---\n";

    std::string host_value = conf.GetValue("database", "host");
    run_test("GetValue should return 'localhost'", host_value == "localhost");

    std::string port_value = conf.GetValue("database", "port");
    run_test("GetValue should return '5432'", port_value == "5432");

    run_test("Check against incorrect value", host_value != "127.0.0.1");

    std::cout << "\n--- All tests complete ---\n";

  } catch (const std::runtime_error &e) {
    std::cerr << "A critical error occurred: " << e.what() << std::endl;
    return 1;
  }

  return 0;
}
