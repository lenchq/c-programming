#include <cstdint>
#include <cstdlib>
#include <iostream>

class Array {
public:
  int32_t *arr;

  Array() {
    arr = static_cast<int *>(malloc(10 * sizeof(int32_t)));
    arr[0] = 1;
    arr[1] = 2;
    arr[2] = 3;
    arr[3] = 4;
    arr[4] = 5;
    arr[5] = 6;
    arr[6] = 7;
  }

  ~Array() { free(arr); }
};

int main() {
{
  Array *n = new Array();

  std::cout << n->arr[0] << std::endl;}

  return 1;
}
