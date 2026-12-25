void moveZeroes(int *nums, int numsSize) {
  int nz = 0;
  for (int i = 0; i < numsSize; ++i) {
      if (nums[i] != 0) {
          int t = nums[i];
          nums[i] = nums[nz];
          nums[nz] = t;
          nz++;
      }
  }
}

int main(void) {

  int a[] = {0, 1, 0, 3, 12};
  moveZeroes(a, 3);
  // [0, 1, 0, 3, 12]
  // [0, 1, 0, 3, 12]
  // Output: [1,3,12,0,0]
  // 
  // [0, 0, 1]
  // [1, 0, 0]

  int b[] = {0};
  moveZeroes(b, 1);
  // Output: [0]

  return 0;
}
