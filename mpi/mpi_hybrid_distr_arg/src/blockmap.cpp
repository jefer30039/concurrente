// Copyright 2025 ECCI-UCR CC-BY-4
#include <cassert>

#include "blockmap.hpp"

int start(const int rank, const int end, const int workers, const int begin) {
  assert(rank >= 0);
  assert(end > 0);
  assert(workers >= 1);
  assert(begin >= 0);
  // TODO(you): Implement block-mapping model
  return 0;
}

int finish(const int rank, const int end, const int workers, const int begin) {
  return start(rank + 1, end, workers, begin);
}
