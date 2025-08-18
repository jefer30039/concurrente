// Copyright 2024 ECCI-UCR CC-BY-4
#include <iostream>

#include "Mpi.hpp"

int main(int argc, char* argv[]) {
  try {
    Mpi mpi(argc, argv);
    if (mpi.rank() > 0) {
      mpi[0] << "Hello from " << mpi.rank();
    } else {
      for (int source = 1; source < mpi.size(); ++source) {
        std::string text;
        int rank = 0;
        mpi[source] >> text >> rank;
        std::cout << source << " says: " << text << rank << std::endl;
      }
    }
  } catch (const std::exception& error) {
    std::cerr << "error: " << error.what() << std::endl;
  }
}
