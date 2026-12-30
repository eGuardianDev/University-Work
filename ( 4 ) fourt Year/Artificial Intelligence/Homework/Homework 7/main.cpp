
#include <bits/stdc++.h>
#include <cmath>
#include <fstream>
#include <iostream>
#include <vector>

const int VECTOR_SIZE = 16; // attributes + party
const int RANDOMIZE_ITERATIONS = 10000;

// const int TEST_PERCENT_SIZE = 20; // %

const int FOLDS = 5;
const int TEN_FOLDS = 10;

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

double compute_bayes(const std::vector<std::string> &data,
                     const std::vector<std::string> &testing, double lamda,
                     int mode) {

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

  // this is the strategy where the "?" is changed to the most seen type of
  // vote;
  std::vector<int> replacement(VECTOR_SIZE, 2);
  if (mode == 1) {
    for (int i = 0; i < VECTOR_SIZE; ++i) {
      int value = overall.votes[i][0] >= overall.votes[i][1] ? 0 : 1;

      replacement[i] = value;

      democrats.votes[i][value] += democrats.votes[i][2];
      republicans.votes[i][value] += republicans.votes[i][2];

      democrats.votes[i][2] = 0;
      republicans.votes[i][2] = 0;
    }
  }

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
        testing_vector[i - 1] = replacement[i - 1];
      } else {
        throw std::invalid_argument("Testing input is invalid");
      }
    }

    int possible_value = (mode == 0) ? 3 : 2;
    double democrat_prod = 0;
    double republican_prod = 0;
    for (int i = 0; i < VECTOR_SIZE; ++i) {

      double a = democrats.votes[i][testing_vector[i]];
      double b = republicans.votes[i][testing_vector[i]];
      // democrat_prod *= ((double)a / democrats.count);
      democrat_prod +=
          std::log(((double)a + lamda) / ((double)democrats.count +
                                          lamda * possible_value)); // laplase
      republican_prod +=
          std::log(((double)b + lamda) / ((double)republicans.count +
                                          lamda * possible_value)); // laplase
    }

    democrat_prod += std::log(p_democrat);
    republican_prod += std::log(p_republican);

    // double p_x = democrat_prod + republican_prod;

    // democrat_prod /= p_x;
    // republican_prod /= p_x;

    correct_count += (democrat_prod > republican_prod) == real_party;
  }

  double acc = (double)correct_count / testing.size();

  return acc;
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

std::vector<std::vector<std::string>>
folds_generation(std::vector<std::string> &data, const int fold_count) {
  std::vector<std::vector<std::string>> folds(fold_count);

  std::vector<std::string> democrates;
  std::vector<std::string> republicants;

  std::vector<std::string> parse;
  for (auto a : data) {
    std::string input = a;
    parse_one_sample(input, parse);
    if (parse[0] == "democrat") {
      democrates.push_back(input);
    } else {
      republicants.push_back(input);
    }
  }

  int index = 0;
  for (auto a : democrates) {
    folds[index % fold_count].push_back(a);
    ++index;
  }
  // don't reset
  for (auto a : republicants) {
    folds[index % fold_count].push_back(a);
    ++index;
  }

  return folds;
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

  randomize(data);

  int n = data.size();

  // int size_of_test = n * TEST_PERCENT_SIZE / 100;

  // training.resize(n - size_of_test);
  // testing.resize(size_of_test);

  std::vector<std::vector<std::string>> folds = folds_generation(data, FOLDS);

  std::vector<std::string> testing = folds.back();

  std::vector<std::string> training;
  for (int i = 0; i < FOLDS - 1; ++i) {
    for (auto a : folds[i]) {
      training.push_back(a);
    }
  }
  std::cout << "1. Train Set Accuracy:" << std::endl
            << "Accuracy: "
            << (compute_bayes(training, training, LAMDA, 0)) * 100 << " % "
            << std::endl;

  auto cv_folds = folds_generation(training, TEN_FOLDS);

  std::cout << "10-Fold Cross-Validation Results:" << std::endl;

  std::vector<double> accuracies;
  for (int i = 0; i < TEN_FOLDS; ++i) {

    std::vector<std::string> training;
    std::vector<std::string> testing;

    for (int j = 0; j < TEN_FOLDS; ++j) {
      if (i == j) {
        testing = cv_folds[j];
      } else {
        for (auto a : cv_folds[j]) {
          training.push_back(a);
        }
      }
    }

    // std::cout << testing.size() << std::endl;
    // std::cout << training.size() << std::endl;

    double a = compute_bayes(training, testing, LAMDA, 0);
    accuracies.push_back(a);
    std::cout << "Accuracy Fold " << i + 1 << ": " << a * 100 << "%"
              << std::endl;
  }

  double mean = 0;
  for (auto a : accuracies) {
    mean += a;
  }
  mean /= TEN_FOLDS;

  double variance = 0;
  for (auto a : accuracies) {
    double diff = a - mean;
    variance += diff * diff;
  }
  variance /= TEN_FOLDS - 1;

  double standard_diviation = std::sqrt(variance);

  std::cout << "Mean: " << mean * 100 << std::endl;
  std::cout << "SD: " << standard_diviation * 100 << " " << std::endl;

  std::cout << "2. Test Set Accuracy:" << std::endl;
  double a = compute_bayes(training, testing, LAMDA, 0);
  std::cout << "Accuracy: " << a * 100 << "%" << std::endl;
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