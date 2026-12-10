#include "include/net.h"

int main() {
  if (service() != 0)
    return 1;
  return 0;
}
