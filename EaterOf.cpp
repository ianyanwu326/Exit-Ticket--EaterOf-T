#include <iostream>
#include <string>
#include <typeinfo>
#include <exception>
using namespace std;

// Custom exception class
class NotEdibleException : public exception {
private:
  string message;
public:
  NotEdibleException(const string& msg) : message(msg) {}

  const char* what() const noexcept override {
    return message.c_str();
  }
};

template <typename T>
class EaterOf {
private:
  T sum;

public:
  EaterOf() : sum(T()) {}

  void eat(T food) {
    cout << "nom-nom" << endl;
    sum = sum + food;
  }

  template <typename U>
  void eat(U food) {
    try {
      throw NotEdibleException(
        "Burp!\n" + to_string(sum) + "\nI can't eat " + to_string(food)
      );
    }
    catch (const NotEdibleException& e) {
      cout << e.what() << endl;
    }
  }

  T burp() {
    return sum;
  }
};

int main() {
  EaterOf<int> intEater;
  EaterOf<double> doubleEater;
  EaterOf<string> stringEater;

  int intFood = 5;
  double doubleFood = 3.14;
  double moreDoubleFood = 7.42;
  string stringFood = "Pizza";

  intEater.eat(intFood);                 // OK
  doubleEater.eat(intFood);              // OK
  stringEater.eat(to_string(intFood));   // OK

  intEater.eat(doubleFood);              // Not edible
  doubleEater.eat(doubleFood);           // OK
  stringEater.eat(to_string(doubleFood));// OK

  intEater.eat(moreDoubleFood);          // Not edible
  doubleEater.eat(moreDoubleFood);       // OK
  stringEater.eat(to_string(moreDoubleFood)); // OK

  intEater.eat(intFood);                 // OK
  doubleEater.eat(doubleFood);           // OK
  stringEater.eat(stringFood);           // OK

  // Burp out the results
  cout << "Int burp: " << intEater.burp() << endl;
  cout << "Double burp: " << doubleEater.burp() << endl;
  cout << "String burp: " << stringEater.burp() << endl;

  return 0;
}
