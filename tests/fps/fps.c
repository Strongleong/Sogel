#define SOGEL_IMPLEMENTATION
#include "sogel.h"

int main(void) {
  sogel_set_fps(50);
  return sogel_get_fps() != 50 || sogel_get_frame_delay_us() != 20000;
}
