#include <errno.h>  // IWYU pragma: keep
#include <inttypes.h>
#include <signal.h>
#include <stdbool.h>
#include <stdint.h>
#include <unistd.h>

#define LOGCIE_MODULE "GAME"
#define LOGCIE_IMPLEMENTATION
#include "./deps/logcie.h"

#define SOGEL_IMPLEMENTATION
#include "sogel.h"

static FILE *log_file = NULL;

void setup_logcie(void) {
  log_file = fopen("game.log", "w");

  if (!log_file) {
    LOGCIE_ERROR("Cold not open log file: %s", strerror(errno));
    return;
  }

  logcie_get_default_sink()->filter = logcie_filter_level_min(LOGCIE_LEVEL_FATAL);

  static Logcie_Sink sink = {
    .formatter = {logcie_token_formatter, "[$M:$L] $m"},
    .writer    = {logcie_file_writer, logcie_file_flush, NULL},
    .filter    = logcie_filter_level_min(LOGCIE_LEVEL_DEBUG),
  };

  sink.writer.data = log_file;

  logcie_add_sink(&sink);
  LOGCIE_DEBUG("Logcie initialized successfuly!");
}

// ==============================

typedef struct ManHello {
  Object     header;
  TermCoords coords;
  int        state;
  SogelTimer anim_timer;
} ManHello;

void update_man_hello(Object *obj, uint64_t delta_ms) {
  ManHello *this = (ManHello *)obj;
  (void)delta_ms;

  if (sogel_is_key_down(SOGEL_KEY_LEFT) && this->coords.x > 0) {
    this->coords.x--;
  }

  if (sogel_is_key_down(SOGEL_KEY_RIGHT) && this->coords.x < sogel_get_width() - 5) {
    this->coords.x++;
  }

  if (sogel_is_key_down(SOGEL_KEY_UP) && this->coords.y > 0) {
    this->coords.y--;
  }

  if (sogel_is_key_down(SOGEL_KEY_DOWN) && this->coords.y < sogel_get_height() - 5) {
    this->coords.y++;
  }
}

void draw_man_hello(Object *obj, uint64_t delta_ms) {
  ManHello *this = (ManHello *)obj;
  (void)delta_ms;

  static const char *man[4][3] = {
    {
      " 0|",
      "/|",
      "/ \\",
    },
    {
      " 0/",
      "/|",
      "/ \\",
    },
    {
      " 0",
      "/|\\",
      "/ \\",
    },
    {
      " 0/",
      "/|",
      "/ \\",
    }
  };

  if (sogel_timer_elapsed(&this->anim_timer)) {
    this->state = (this->state + 1) % 4;
  }

  for (uint8_t i = 0; i < 3; i++) {
    sogel_draw_text(this->coords.x, this->coords.y + i, man[this->state][i], 5);
  }
}

static ManHello man_hello = {
  .header = {
    .draw   = draw_man_hello,
    .update = update_man_hello,
  },
  .coords = {
    .x = 30,
    .y = 2,
  },
  .state      = 0,
  .anim_timer = {500, 0},
};

// ==============================

typedef struct ScrollingText {
  Object      header;
  TermCoords  coords;
  const char *text;
  uint16_t    width;
  uint16_t    offset;
  SogelTimer  scroll_timer;
} ScrollingText;

void draw_scrolling_text(Object *obj, uint64_t delta_ms) {
  ScrollingText *this = (ScrollingText *)obj;
  (void)delta_ms;

  size_t text_len = strlen(this->text);

  if (text_len == 0) {
    return;
  }

  if (sogel_timer_elapsed(&this->scroll_timer)) {
    this->offset = (this->offset + 1) % text_len;
  }

  size_t copy_len = this->width;

  if (this->offset + copy_len > text_len) {
    copy_len = text_len - this->offset;
    sogel_draw_text(this->coords.x + (int32_t)copy_len, this->coords.y, this->text, this->width - copy_len);
  }

  sogel_draw_text(this->coords.x, this->coords.y, this->text + this->offset, copy_len);
}

static ScrollingText scrolling_text = {
  .header = {
    .draw   = draw_scrolling_text,
    .update = NULL,
  },
  .coords = {
    .x = 10,
    .y = 10,
  },
  .text         = "THIS TEXT TOO LONG SO IT SCROLLS EVERY 0.2 SECONDS PER CHAR   ",
  .width        = 25,
  .offset       = 0,
  .scroll_timer = {200, 0},
};

// ==============================

typedef struct Counter {
  Object      header;
  TermCoords  coords;
  uint64_t    counter;
  const char *label;
  SogelTimer  inc_timer;
} Counter;

void draw_counter(Object *obj, uint64_t delta_ms) {
  Counter *this = (Counter *)obj;
  (void)delta_ms;

  if (sogel_timer_elapsed(&this->inc_timer)) {
    this->counter++;
  }

  sogel_draw_textf(this->coords.x, this->coords.y, "%s%" PRIu64, this->label, this->counter);
}

static Counter counter = {
  .header = {
    .draw   = draw_counter,
    .update = NULL,
  },
  .coords = {
    .x = 15,
    .y = 16,
  },
  .counter   = 0,
  .label     = "1 second counter: ",
  .inc_timer = {1000, 0},
};

// ==============================

typedef struct {
  Object     header;
  TermCoords coords;
  float      x_sub;
  float      y_sub;
  float      speed_x;
  float      speed_y;
  bool       use_delta;
} Ball;

void update_ball(Object *obj, uint64_t delta_ms) {
  Ball *this = (Ball *)obj;

  float delta_sec = delta_ms / 1000.0f;

  if (this->use_delta) {
    this->x_sub += this->speed_x * delta_sec;
    this->y_sub += this->speed_y * delta_sec;
  } else {
    this->x_sub += this->speed_x;
    this->y_sub += this->speed_y;
  }

  if (this->x_sub < 0) {
    this->x_sub   = 0;
    this->speed_x = -this->speed_x;
  } else if (this->x_sub > sogel_get_width() - 1) {
    this->x_sub   = sogel_get_width() - 1.0f;
    this->speed_x = -this->speed_x;
  }

  if (this->y_sub < 0) {
    this->y_sub   = 0;
    this->speed_y = -this->speed_y;
  } else if (this->y_sub > sogel_get_height() - 1) {
    this->y_sub   = sogel_get_height() - 1.0f;
    this->speed_y = -this->speed_y;
  }

  this->coords.x = (int32_t)this->x_sub;
  this->coords.y = (int32_t)this->y_sub;

  if (sogel_is_key_pressed(SOGEL_KEY_SPACE)) {
    this->use_delta = !this->use_delta;
  }
}

void draw_ball(Object *obj, uint64_t delta_ms) {
  (void)delta_ms;
  Ball *this = (Ball *)obj;

  sogel_set_color(SOGEL_YELLOW, SOGEL_DEFAULT);
  sogel_draw_char(this->coords.x, this->coords.y, 'O');
  sogel_set_color(SOGEL_DEFAULT, SOGEL_DEFAULT);
}

static Ball ball = {
  .header = {
    .update = update_ball,
    .draw   = draw_ball,
  },
  .coords = {
    .x = 10,
    .y = 10,
  },
  .x_sub     = 10.0f,
  .y_sub     = 10.0f,
  .speed_x   = 15.0f,
  .speed_y   = 8.0f,
  .use_delta = true,
};

// ==============================

void draw_help_text(Object *obj, uint64_t delta_ms) {
  (void)delta_ms;
  (void)obj;
  const char *text =
    "Press <ESC> to quit. Use <UP>, <DOWN>, <LEFT> and <RIGHT> keys to control the waving man. "
    "(press <SPACE> to flip) Ball uses delta: ";
  sogel_draw_textf(0, 0, "%s%s", text, ball.use_delta ? "yes" : "no");
}

static Object help_text = {
  .draw   = draw_help_text,
  .update = NULL,
};

// ==============================

#define TRAIL_CAPACITY 64

typedef struct Trail {
  int16_t  x;
  int16_t  y;
  uint64_t ts;
} Trail;

typedef struct MouseBrush {
  Object header;
  char   brush;

  Trail trail[TRAIL_CAPACITY];

  uint16_t trail_head;
  uint16_t trail_count;
} MouseBrush;

void update_mouse_brush(Object *obj, uint64_t delta_ms) {
  MouseBrush *this = (MouseBrush *)obj;
  (void)delta_ms;

  if (!sogel_is_mouse_down_any(SOGEL_MOUSE_ANY)) {
    return;
  }

  int16_t  x   = sogel_get_mouse_x();
  int16_t  y   = sogel_get_mouse_y();
  uint64_t now = sogel_get_time_ms();

  if (this->trail_count > 0) {
    Trail *last = &this->trail[(this->trail_head + TRAIL_CAPACITY - 1) % TRAIL_CAPACITY];

    if (last->x == x && last->y == y) {
      last->ts = now;
      return;
    }
  }

  this->trail[this->trail_head] = (Trail){x, y, now};
  this->trail_head              = (this->trail_head + 1) % TRAIL_CAPACITY;

  if (this->trail_count < TRAIL_CAPACITY) {
    this->trail_count++;
  }
}

void draw_mouse_brush(Object *obj, uint64_t delta_ms) {
  MouseBrush *this = (MouseBrush *)obj;
  (void)delta_ms;

  uint64_t now   = sogel_get_time_ms();
  uint16_t start = (this->trail_head + TRAIL_CAPACITY - this->trail_count) % TRAIL_CAPACITY;

  static const struct {
    char     ch;
    uint32_t color;
  } fade[] = {
    {'#', 0xBFFFFF},
    {'%', 0x45E6FF},
    {'*', 0x439AFF},
    {'+', 0x7966F5},
    {':', 0x9251BF},
    {'.', 0x653F80},
  };

  const uint32_t trail_lifetime_ms = 700;

  for (uint16_t i = 0; i < this->trail_count; i++) {
    uint16_t idx = (start + i) % TRAIL_CAPACITY;
    int16_t  x   = this->trail[idx].x;
    int16_t  y   = this->trail[idx].y;
    uint64_t age = now - this->trail[idx].ts;

    if (age >= trail_lifetime_ms) {
      continue;
    }

    size_t step = age * (sizeof(fade) / sizeof(fade[0])) / trail_lifetime_ms;
    sogel_set_color(sogel_color(fade[step].color), SOGEL_DEFAULT);
    sogel_draw_char(x, y, fade[step].ch);
  }

  if (sogel_is_mouse_down(SOGEL_MOUSE_LEFT)) {
    sogel_set_color(SOGEL_WHITE, SOGEL_BLUE);
    sogel_draw_char(sogel_get_mouse_x(), sogel_get_mouse_y(), this->brush);
  }

  sogel_set_color(SOGEL_DEFAULT, SOGEL_DEFAULT);
}

static MouseBrush mouse_brush = {
  .header      = {.draw = draw_mouse_brush, .update = update_mouse_brush},
  .brush       = '#',
  .trail_head  = 0,
  .trail_count = 0,
};

// ==============================

typedef struct FpsOverlay {
  Object   header;
  uint64_t accum_ms;
  uint32_t frame_count;
  uint32_t fps;
} FpsOverlay;

void draw_fps_overlay(Object *obj, uint64_t delta_ms) {
  FpsOverlay *fps = (FpsOverlay *)obj;

  fps->accum_ms += delta_ms;
  fps->frame_count += 1;

  if (fps->accum_ms >= 1000) {
    fps->fps         = (uint32_t)((fps->frame_count * 1000) / fps->accum_ms);
    fps->frame_count = 0;
    fps->accum_ms    = 0;
  }

  LOGCIE_DEBUG("FPS: %" PRIu32 ", dt: %" PRIu64 " ms", fps->fps, delta_ms);
  const char *focus = sogel_is_focused() ? "Focused" : "Not focused";
  sogel_draw_textf(0, sogel_get_height() - 2, "FPS: %" PRIu32 "  dt: %" PRIu64 " ms  %s", fps->fps, delta_ms, focus);
}

static FpsOverlay fps_overlay = {
  .header = {
    .draw   = draw_fps_overlay,
    .update = NULL,
  },
  .accum_ms    = 0,
  .frame_count = 0,
  .fps         = 0,
};

// ==============================

static bool run = true;

void intHandler(int dummy) {
  (void)dummy;
  run = false;
}

int main(void) {
  signal(SIGINT, intHandler);

  setup_logcie();
  sogel_init(60);

  sogel_add_object(&help_text);
  sogel_add_object(&mouse_brush.header);
  sogel_add_object(&ball.header);
  sogel_add_object(&scrolling_text.header);
  sogel_add_object(&counter.header);
  sogel_add_object(&man_hello.header);
  sogel_add_object(&fps_overlay.header);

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

    sogel_update();
    sogel_draw();
    sogel_end_frame();
  }

  sogel_deinit();
  logcie_flush();

  if (log_file) {
    fclose(log_file);
  }

  return 0;
}
