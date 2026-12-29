#include <signal.h>

#define SOGEL_IMPLEMENTATION
#include <sogel.h>

static bool run = true;

void intHandler(int dummy) {
  (void)dummy;
  run = false;
}

int main(void) {
  signal(SIGINT, intHandler);

  SOGEL_ASSERT(false, "yo %s", "skrew");

  sogel_init(60);

  while (run) {
    sogel_begin_frame();

    SogelEvent e;

    while (sogel_next_event(&e)) {
      switch (e.type) {
        case SOGEL_EVENT_QUIT:
          run = false;
          break;

        case SOGEL_EVENT_KEY_DOWN:
          if (e.key.key == SOGEL_KEY_ESC) {
            run = false;
          }

          break;

        case SOGEL_EVENT_RESIZE:
          sogel_clear_term();
          break;

        default:
          break;
      }
    }

    sogel_end_frame();
  }

  sogel_deinit();
  return 0;
}
