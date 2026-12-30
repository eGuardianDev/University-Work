
#include <bits/stdc++.h>
#include <cmath>
#include <fstream>
#include <iostream>
#include <vector>

const int VECTOR_SIZE = 16; // attributes + party
const int RANDOMIZE_ITERATIONS = 10000;

const int TEST_PERCENT_SIZE = 20; // %

const int SAMPLES_LAPLASE = 3;
const double LAMDA = 1.0f;

bool open_file(const std::string file_name, std::vector<std::string> &result) {

  std::ifstream file(file_name);

  if (!file.is_open()) {
    return false;
  }

  std::string line = "";
  while (std::getline(file, line)) {
    result.push_back(line);
  }
  file.close();
  return true;
}

inline bool parse_one_sample(std::string input,
                             std::vector<std::string> &data) {

  if (input == "") {
    return false;
  }

  std::stringstream ss(input);

  std::vector<std::string> temp;

  while (ss.good()) {
    std::string substr = "";
    getline(ss, substr, ',');
    temp.push_back(substr);
  }

  if (temp.size() == VECTOR_SIZE + 1) {
    std::swap(temp, data);
  }
  return true;
}

void compute_to_vector(std::vector<int> &out,
                       const std::vector<std::string> &in) {

  for (int i = 0; i < in.size(); ++i) {
  }
}

struct data_found {
  std::string type = "";
  std::vector<std::vector<int>> votes; // attribute -> vote type -> count
  int count = 0;
};

void display(data_found structs) {

  std::cout << structs.type << " count: " << structs.count << std::endl;

  for (int i = 0; i < structs.votes.size(); ++i) {
    std::cout << i << ": ";
    for (int j = 0; j < structs.votes[i].size(); j++) {
      std::cout << structs.votes[i][j] << " ";
    }
    std::cout << std::endl;
  }
}

void compute_bayes(const std::vector<std::string> &data,
                   const std::vector<std::string> &testing) {

  // data storage
  data_found democrats{
      "democrat",
      std::vector<std::vector<int>>(VECTOR_SIZE, std::vector<int>(3, 0)), 0};
  data_found republicans{
      "republican",
      std::vector<std::vector<int>>(VECTOR_SIZE, std::vector<int>(3, 0)), 0};
  data_found overall{
      "overall",
      std::vector<std::vector<int>>(VECTOR_SIZE, std::vector<int>(3, 0)), 0};

  // parse data
  std::vector<std::string> parse;
  for (auto input : data) {
    parse.clear();
    parse_one_sample(input, parse);

    if (parse[0] == "democrat") {
      ++democrats.count;
      for (int i = 0; i < (VECTOR_SIZE); ++i) {
        if (parse[i + 1] == "y") {
          democrats.votes[i][0] += 1;
          overall.votes[i][0] += 1;
        } else if (parse[i + 1] == "n") {
          democrats.votes[i][1] += 1;
          overall.votes[i][1] += 1;
        } else if (parse[i + 1] == "?") {
          democrats.votes[i][2] += 1;
          overall.votes[i][2] += 1;
        }
      }
    } else {
      ++republicans.count;
      for (int i = 0; i < (VECTOR_SIZE); ++i) {
        if (parse[i + 1] == "y") {
          republicans.votes[i][0] += 1;
          overall.votes[i][0] += 1;
        } else if (parse[i + 1] == "n") {
          republicans.votes[i][1] += 1;
          overall.votes[i][1] += 1;
        } else if (parse[i + 1] == "?") {
          republicans.votes[i][2] += 1;
          overall.votes[i][2] += 1;
        }
      }
    }
  }

  // std::cout << democrats.count << " | " << republicans.count << std::endl;
  // display(democrats);
  overall.count = democrats.count + republicans.count;

  double p_democrat = (double)(democrats.count / (double)(overall.count));
  double p_republican = (double)republicans.count / (double)(overall.count);

  int correct_count = 0;
  for (int i = 0; i < testing.size(); ++i) {
    std::string input = testing[i];

    std::vector<std::string> parse;

    std::vector<int> testing_vector(VECTOR_SIZE);
    parse.clear();
    parse_one_sample(input, parse);

    int real_party = (parse[0] == "democrat");

    for (int i = 1; i <= (VECTOR_SIZE); ++i) {
      if (parse[i] == "y") {
        testing_vector[i - 1] = 0;
      } else if (parse[i] == "n") {
        testing_vector[i - 1] = 1;
      } else if (parse[i] == "?") {
        testing_vector[i - 1] = 2;
      } else {
        throw std::invalid_argument("Testing input is invalid");
      }
    }

    double democrat_prod = 0;
    double republican_prod = 0;
    for (int i = 0; i < VECTOR_SIZE; ++i) {

      double a = democrats.votes[i][testing_vector[i]];
      double b = republicans.votes[i][testing_vector[i]];
      // democrat_prod *= ((double)a / democrats.count);
      democrat_prod +=
          std::log(((double)a + LAMDA) / ((double)democrats.count +
                                         LAMDA * SAMPLES_LAPLASE)); // laplase
      republican_prod +=
          std::log(((double)b + LAMDA) / ((double)republicans.count +
                                         LAMDA * SAMPLES_LAPLASE)); // laplase
    }

    democrat_prod += std::log(p_democrat);
    republican_prod += std::log(p_republican);

    // double p_x = democrat_prod + republican_prod;

    // democrat_prod /= p_x;
    // republican_prod /= p_x;

    correct_count += (democrat_prod > republican_prod) == real_party;
  }

  std::cout << "Accuracy:" << (double)correct_count / testing.size()
            << std::endl;
}

uint32_t seed = 123456789; // nonzero

uint32_t xorshift32() {
  seed ^= seed << 13;
  seed ^= seed >> 17;
  seed ^= seed << 5;
  return seed;
}

uint32_t randomRange(uint32_t a, uint32_t b) {
  return a + xorshift32() % (b - a);
}

void randomize(std::vector<std::string> &data) {
  int n = data.size();
  for (int i = 0; i < RANDOMIZE_ITERATIONS; ++i) {
    int a = randomRange(0, n);
    int b = randomRange(0, n);
    if (a != b) {
      std::swap(data[a], data[b]);
    }
  }
}

int main() {

  const std::string file_name = "house-votes-84.data";

  std::vector<std::string> data;

  if (!open_file(file_name, data)) {
    std::cout << "File not opened" << std::endl;
    return 1;
  }

  if (data.empty()) {
    std::cout << "File was empty" << std::endl;
    return 2;
  }

  std::vector<std::string> training;
  std::vector<std::string> testing;

  randomize(data);

  int n = data.size();

  int size_of_test = n * TEST_PERCENT_SIZE / 100;

  // training.resize(n - size_of_test);
  // testing.resize(size_of_test);

  for (int i = 0; i <= 4; ++i) {

    training.clear();
    testing.clear();
    int part = i; // [0,4] for 20% size
    for (int i = 0; i < n; ++i) {
      if (i >= part * size_of_test && i < (part + 1) * size_of_test) {
        testing.push_back(data[i]);
      } else {
        training.push_back(data[i]);
      }
    }

    std::cout << testing.size() << std::endl;
    std::cout << training.size() << std::endl;

    compute_bayes(training, testing);
  }

  // split data
  // randomize & statification

  // handle the "?"
  // check log
  // do laplase

  // - ? missing data
  // third option
  //

  // laplas - add 1? to everything
  // lamba - test with diff

  // 80 : 20 testing data set
  // randomize them
  // statification?

  // input 0;1
  //  0 -> ? means holded
  //  1 -> ? our choice

  // output
  //  accuracy of:
  //  - trained model
  //  - accuracy and standard diviation, 10 fold cross test?

  // accuracy for trainig set
  // average accuracy and standard diviation for 1 fold cross validation
  // accuracy over testing set

  return 0;
}