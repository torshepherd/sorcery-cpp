#pragma once

#include <cstdio>

int AUTORELAD_WRAPPED_MAIN();
int main() {
  printf("Started the program\n\n%s\n\n", __BASE_FILE__);
  while (true) {
    // Run the wrapped main
    AUTORELAD_WRAPPED_MAIN();
    break;
  }
}

#define main AUTORELAD_WRAPPED_MAIN