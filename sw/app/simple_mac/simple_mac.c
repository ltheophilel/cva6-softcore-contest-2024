//--------------------------------------------------------------------------
// Input/Reference Data

#include "simple_dataset1.h"

//--------------------------------------------------------------------------
// mac function

int mac_c(int n, unsigned* a, int* b){
  int res = 0;
  for (int i=0; i < n; i++){
    res += a[i] * b[i];
  }
  return res;
}

inline int mac_ass(int n, unsigned* a, int* b){
  int res = 0;
  for (int i = 0; i < n/2; i++){
    asm volatile
    (
      "lw   t1,     %[offset1](%[a_ptr])\n\t"
      "lw   t2,     %[offset1](%[b_ptr])\n\t"
      "mul  t3,     t1,  t2\n\t"
      "add  %[res], %[res], t3\n\t"
      "lw   t1,     %[offset2](%[a_ptr])\n\t"
      "lw   t2,     %[offset2](%[b_ptr])\n\t"
      "mul  t3,     t1,  t2\n\t"
      "add  %[res], %[res], t3\n\t"
      : [res] "+r" (res)
      : [a_ptr] "r" (a), [b_ptr] "r" (b), [offset1] "i" (8*i), [offset2] "i" (8*i+4)
    );
  }
  return res;
}

inline int mac_ass2(int n, unsigned* a, int* b){
  int res = 0;
  for (int i = 0; i < n/2; i++){
      // To complete with a better arrangement to have less stalls
    /*asm volatile
    (
      : [res] "+r" (res)
      : [a_ptr] "r" (a), [b_ptr] "r" (b), [offset1] "i" (8*i), [offset2] "i" (8*i+4)
    );*/
  }
  return res;
}

//--------------------------------------------------------------------------
// Main
int main()
{
  int sum = 0;
  sum = mac_c(DATA_SIZE, input1_data, input2_data);
  //sum = mac_ass(DATA_SIZE, input1_data, input2_data);
  //sum = mac_ass2(DATA_SIZE, input1_data, input2_data);
  return sum == 104;
}
