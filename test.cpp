#include <assert.h>
#include <chrono>
#include <fstream>
#include <iostream>
#include <numa.h>

#define SIZE 1e8L

int main(void) {

  // assert(numa_available() >= 0);

  // CPU bound to node 0.
  // assert(numa_run_on_node(0) == 0);

  // Memory bound to node 0.
  // struct bitmask bm;
  // unsigned long mask = (1 << 0);
  // bm.maskp = &mask;
  // bm.size = 2;

  // numa_set_membind(&bm);

  std::chrono::high_resolution_clock::time_point start =
      std::chrono::high_resolution_clock::now();

  long pos;
  long *p = (long *)malloc(SIZE *
                           sizeof(long)); // 8 * 10 ^ 8 bytes = 762.939453125 MB
  assert(p != NULL);
  std::ifstream file("input.txt");
  while (file >> pos) {
    p[pos] = pos * pos + 3;
  }
  for (long i = 0; i < SIZE; ++i) {
    assert(p[i] == i * i + 3);
  }
  free(p);
  std::chrono::high_resolution_clock::time_point end =
      std::chrono::high_resolution_clock::now();
  std::chrono::duration<double, std::milli> duration_sec =
      std::chrono::duration_cast<std::chrono::duration<double, std::milli>>(
          end - start);
  std::cout << "DONE." << "\n";
  std::cout << duration_sec.count() / 1000 << " seconds.\n";
}