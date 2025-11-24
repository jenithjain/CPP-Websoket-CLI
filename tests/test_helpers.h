#ifndef TEST_HELPERS_H_
#define TEST_HELPERS_H_

#include <iostream>
#include <string>
#include <sstream>

namespace testing {

class TestResult {
 public:
  TestResult() : passed_(0), failed_(0) {}

  void Pass(const std::string& test_name) {
    passed_++;
    std::cout << "[PASS] " << test_name << "\n";
  }

  void Fail(const std::string& test_name, const std::string& message) {
    failed_++;
    std::cout << "[FAIL] " << test_name << ": " << message << "\n";
  }

  void PrintSummary() {
    std::cout << "\n========================================\n";
    std::cout << "Test Summary:\n";
    std::cout << "  Passed: " << passed_ << "\n";
    std::cout << "  Failed: " << failed_ << "\n";
    std::cout << "  Total:  " << (passed_ + failed_) << "\n";
    std::cout << "========================================\n";
  }

  bool AllPassed() const { return failed_ == 0; }
  int GetFailedCount() const { return failed_; }

 private:
  int passed_;
  int failed_;
};

#define ASSERT_TRUE(condition, result, test_name) \
  do { \
    if (condition) { \
      result.Pass(test_name); \
    } else { \
      result.Fail(test_name, "Assertion failed: " #condition); \
    } \
  } while (0)

#define ASSERT_FALSE(condition, result, test_name) \
  do { \
    if (!(condition)) { \
      result.Pass(test_name); \
    } else { \
      result.Fail(test_name, "Assertion failed: !(" #condition ")"); \
    } \
  } while (0)

#define ASSERT_EQ(expected, actual, result, test_name) \
  do { \
    if ((expected) == (actual)) { \
      result.Pass(test_name); \
    } else { \
      result.Fail(test_name, "Assertion failed: values not equal"); \
    } \
  } while (0)

}  // namespace testing

#endif  // TEST_HELPERS_H_
