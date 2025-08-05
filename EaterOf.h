#ifndef EATEROF_H
#define EATEROF_H

#include <iostream>
#include <string>
#include <type_traits>

using namespace std;

template<typename T>
class EaterOf {
private:
  T sum;

public:
  EaterOf() {
    if constexpr (is_arithmetic<T>::value) {
      sum = 0;
    }
    else if constexpr (is_same<T, string>::value) {
      sum = "";
    }
    else {
      sum = T(); // fallback default
    }
  }

  class NotEdibleException : public exception {
  private:
    string message;
  public:
    NotEdibleException(const T& food, const T& currentSum) {
      message = "Burp! \n" + to_string(currentSum) + "\nI can't eat " + to_string(food);
    }

    const char* what() const noexcept override {
      return message.c_str();
    }
  };

  void eat(const T& food) {
    try {
      sum = sum + food;
      cout << "nom-nom" << endl;
    }
    catch (...) {
      try {
        throw NotEdibleException(food, sum);
      }
      catch (const NotEdibleException& e) {
        cout << e.what() << endl;
      }
    }
  }

  T burp() const {
    return sum;
  }
};

#endif // EATEROF_H
