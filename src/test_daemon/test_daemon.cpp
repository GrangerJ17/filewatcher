#include <iostream> 


int main() {

  std::string input {};

  while (true) {
    std::cin >> input;
    std::cout << "Message detected: " << input << std::endl;

    input.clear();
  }
}
