#ifndef SOGEL_H
#define SOGEL_H

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define SOGEL_VERSION_MAJOR         0
#define SOGEL_VERSION_MINOR         7
#define SOGEL_VERSION_RELEASE       0
#define SOGEL_VERSION_NUMBER        (SOGEL_VERSION_MAJOR * 100 * 100 + SOGEL_VERSION_MINOR * 100 + SOGEL_VERSION_RELEASE)
#define SOGEL_VERSION_FULL          SOGEL_VERSION_MAJOR.SOGEL_VERSION_MINOR.SOGEL_VERSION_RELEASE
#define SOGEL_QUOTE(str)            #str
#define SOGEL_EXPAND_AND_QUOTE(str) SOGEL_QUOTE(str)
#define SOGEL_VERSION_STRING        SOGEL_EXPAND_AND_QUOTE(SOGEL_VERSION_FULL)

#if defined(__linux__) || defined(__unix__) || defined(__APPLE__)
#define SOGEL_PLATFORM_UNIX
#include <time.h>
#include <unistd.h>
#elif defined(_WIN32)
#error "Windows is not supported for now"
// #define SOGEL_PLATFORM_WINDOWS
// #include <windows.h>
#else
#error "Unsupported platform"
#endif

#ifndef SOGEL_MAX_WIDTH
#define SOGEL_MAX_WIDTH 200
#endif

#ifndef SOGEL_MAX_HEIGHT
#define SOGEL_MAX_HEIGHT 100
#endif

#ifndef SOGEL_MAX_OBJECTS
#define SOGEL_MAX_OBJECTS 1024
#endif

#ifndef SOGEL_MAX_EVENTS
#define SOGEL_MAX_EVENTS 256
#endif

#ifndef SOGEL_INPUT_BUFFER_SIZE
#define SOGEL_INPUT_BUFFER_SIZE 32
#endif

#ifndef SOGEL_ESCAPE_TIMEOUT_MS
#define SOGEL_ESCAPE_TIMEOUT_MS 30
#endif

#ifndef SOGEL_RESIZE_DEBOUNCE_MS
#define SOGEL_RESIZE_DEBOUNCE_MS 50
#endif

#define SOGEL_BACKEND_TERMINAL 0

#ifndef SOGEL_BACKEND
#define SOGEL_BACKEND SOGEL_BACKEND_TERMINAL
#endif

#if SOGEL_BACKEND == SOGEL_BACKEND_TERMINAL
#define SOGEL_ANSI_ALT_ON          "\033[?1049h"
#define SOGEL_ANSI_ALT_OFF         "\033[?1049l"
#define SOGEL_ANSI_CLEAR_SCREEN    "\033[2J"
#define SOGEL_ANSI_HOME            "\033[H"
#define SOGEL_ANSI_CURSOR_HIDE     "\033[?25l"
#define SOGEL_ANSI_CURSOR_SHOW     "\033[?25h"
#define SOGEL_ANSI_MOUSE_TRACK_ON  "\033[?1003h"
#define SOGEL_ANSI_MOUSE_TRACK_OFF "\033[?1003l"
#define SOGEL_ANSI_FOCUS_ON        "\033[?1004h"
#define SOGEL_ANSI_FOCUS_OFF       "\033[?1004l"
#define SOGEL_ANSI_SGR_ON          "\033[?1006h"
#define SOGEL_ANSI_SGR_OFF         "\033[?1006l"
#define SOGEL_ANSI_COLOR_RESET     "\033[39;49m"
#define SOGEL_ANSI_ESC             27
#define SOGEL_ANSI_CSI             '['
#define SOGEL_ANSI_MOUSE_PREFIX    '<'
#define SOGEL_ANSI_MOUSE_PRESS     'M'
#define SOGEL_ANSI_MOUSE_RELEASE   'm'
#else
#error "Only Unix+Term is supported"
#endif

// NOTE: For now for terminal backend there is no difference between lowercase and uppercase letters
#if SOGEL_BACKEND == SOGEL_BACKEND_TERMINAL
#define SOGEL_KEY_UP           256
#define SOGEL_KEY_DOWN         257
#define SOGEL_KEY_LEFT         258
#define SOGEL_KEY_RIGHT        259
#define SOGEL_KEY_HOME         260
#define SOGEL_KEY_END          261
#define SOGEL_KEY_INSERT       262
#define SOGEL_KEY_DELETE       263
#define SOGEL_KEY_PAGE_UP      264
#define SOGEL_KEY_PAGE_DOWN    265
#define SOGEL_KEY_F1           266
#define SOGEL_KEY_F2           267
#define SOGEL_KEY_F3           268
#define SOGEL_KEY_F4           269
#define SOGEL_KEY_F5           270
#define SOGEL_KEY_F6           271
#define SOGEL_KEY_F7           272
#define SOGEL_KEY_F8           273
#define SOGEL_KEY_F9           274
#define SOGEL_KEY_F10          275
#define SOGEL_KEY_F11          276
#define SOGEL_KEY_F12          277
#define SOGEL_KEY_ESC          27
#define SOGEL_KEY_ENTER        '\n'
#define SOGEL_KEY_BACKSPACE    8
#define SOGEL_KEY_TAB          9
#define SOGEL_KEY_RETURN       13
#define SOGEL_KEY_A            'A'
#define SOGEL_KEY_B            'B'
#define SOGEL_KEY_C            'C'
#define SOGEL_KEY_D            'D'
#define SOGEL_KEY_E            'E'
#define SOGEL_KEY_F            'F'
#define SOGEL_KEY_G            'G'
#define SOGEL_KEY_H            'H'
#define SOGEL_KEY_I            'I'
#define SOGEL_KEY_J            'J'
#define SOGEL_KEY_K            'K'
#define SOGEL_KEY_L            'L'
#define SOGEL_KEY_M            'M'
#define SOGEL_KEY_N            'N'
#define SOGEL_KEY_O            'O'
#define SOGEL_KEY_P            'P'
#define SOGEL_KEY_Q            'Q'
#define SOGEL_KEY_R            'R'
#define SOGEL_KEY_S            'S'
#define SOGEL_KEY_T            'T'
#define SOGEL_KEY_U            'U'
#define SOGEL_KEY_V            'V'
#define SOGEL_KEY_W            'W'
#define SOGEL_KEY_X            'X'
#define SOGEL_KEY_Y            'Y'
#define SOGEL_KEY_Z            'Z'
#define SOGEL_KEY_0            '0'
#define SOGEL_KEY_1            '1'
#define SOGEL_KEY_2            '2'
#define SOGEL_KEY_3            '3'
#define SOGEL_KEY_4            '4'
#define SOGEL_KEY_5            '5'
#define SOGEL_KEY_6            '6'
#define SOGEL_KEY_7            '7'
#define SOGEL_KEY_8            '8'
#define SOGEL_KEY_9            '9'
#define SOGEL_KEY_SPACE        ' '
#define SOGEL_KEY_EXCLAIM      '!'
#define SOGEL_KEY_QUOTE        '"'
#define SOGEL_KEY_HASH         '#'
#define SOGEL_KEY_DOLLAR       '$'
#define SOGEL_KEY_PERCENT      '%'
#define SOGEL_KEY_AMPERSAND    '&'
#define SOGEL_KEY_SINGLEQUOTE  '\''
#define SOGEL_KEY_LEFTPAREN    '('
#define SOGEL_KEY_RIGHTPAREN   ')'
#define SOGEL_KEY_ASTERISK     '*'
#define SOGEL_KEY_PLUS         '+'
#define SOGEL_KEY_COMMA        ','
#define SOGEL_KEY_MINUS        '-'
#define SOGEL_KEY_DOT          '.'
#define SOGEL_KEY_SLASH        '/'
#define SOGEL_KEY_COLON        ':'
#define SOGEL_KEY_SEMICOLON    ';'
#define SOGEL_KEY_LESS         '<'
#define SOGEL_KEY_EQUAL        '='
#define SOGEL_KEY_GREATER      '>'
#define SOGEL_KEY_QUESTION     '?'
#define SOGEL_KEY_AT           '@'
#define SOGEL_KEY_LEFTBRACKET  '['
#define SOGEL_KEY_RIGHTBRACKET ']'
#define SOGEL_KEY_BACKSLASH    '\\'
#define SOGEL_KEY_CARET        '^'
#define SOGEL_KEY_UNDERSCORE   '_'
#define SOGEL_KEY_BACKQUOTE    '`'
#define SOGEL_KEY_LEFTBRACE    '{'
#define SOGEL_KEY_RIGHTBRACE   '}'
#define SOGEL_KEY_PIPE         '|'
#define SOGEL_KEY_TILDE        '~'
#define SOGEL_MOD_SHIFT        (1u << 0)
#define SOGEL_MOD_ALT          (1u << 1)
#define SOGEL_MOD_CTRL         (1u << 2)
#define SOGEL_MOUSE_LEFT       (1u << 0)
#define SOGEL_MOUSE_MIDDLE     (1u << 1)
#define SOGEL_MOUSE_RIGHT      (1u << 2)
#define SOGEL_MOUSE_ANY        0xFFu
#else
#error "Keycodes only Unix+Term are supported"
#endif

#ifndef SOGEL_LOG
#ifdef LOGCIE
#ifdef LOGCIE_VA_LOGS
#define SOGEL_LOG(level, msg, ...) LOGCIE_LOG_MOD_VA("SOGEL", level, msg, __VA_ARGS__)
#else
#define SOGEL_LOG(level, ...) LOGCIE_LOG_MOD("SOGEL", level, __VA_ARGS__)
#endif
#else
#define SOGEL_LOG(level, ...)
#endif
#endif

#define SOGEL_LOG_TRACE(...)   SOGEL_LOG(TRACE, __VA_ARGS__)
#define SOGEL_LOG_DEBUG(...)   SOGEL_LOG(DEBUG, __VA_ARGS__)
#define SOGEL_LOG_VERBOSE(...) SOGEL_LOG(VERBOSE, __VA_ARGS__)
#define SOGEL_LOG_INFO(...)    SOGEL_LOG(INFO, __VA_ARGS__)
#define SOGEL_LOG_WARN(...)    SOGEL_LOG(WARN, __VA_ARGS__)
#define SOGEL_LOG_ERROR(...)   SOGEL_LOG(ERROR, __VA_ARGS__)
#define SOGEL_LOG_FATAL(...)   SOGEL_LOG(FATAL, __VA_ARGS__)

#ifdef LOGCIE
#define SOGEL_ASSERT_LOG(...) SOGEL_LOG_FATAL(__VA_ARGS__)
#else
#define SOGEL_ASSERT_LOG(...) fprintf(stderr, __VA_ARGS__)
#endif

#ifndef SOGEL_ASSERT
#define SOGEL_ASSERT(cond, msg, ...)                             \
  do {                                                           \
    if (!(cond)) {                                               \
      SOGEL_ASSERT_LOG("Assertion failed: " #msg, ##__VA_ARGS__); \
      sogel_deinit();                                            \
      abort();                                                   \
    }                                                            \
  } while (0)
#endif

#ifndef SOGEL_DEF
#define SOGEL_DEF extern
#endif

typedef struct Object Object;
typedef void(ObjectUpdateFn)(Object *obj, uint64_t delta_ms);
typedef void(ObjectDrawFn)(Object *obj, uint64_t delta_ms);

// ARGB
typedef union SogelColor {
  uint32_t value;
  struct {
    uint8_t b;
    uint8_t g;
    uint8_t r;
    uint8_t a;
  };
} SogelColor;

#define SOGEL_DEFAULT ((SogelColor){.value = 0x00000000})
#define SOGEL_BLACK   ((SogelColor){.value = 0xFF000000})
#define SOGEL_WHITE   ((SogelColor){.value = 0xFFFFFFFF})
#define SOGEL_RED     ((SogelColor){.value = 0xFFFF0000})
#define SOGEL_GREEN   ((SogelColor){.value = 0xFF00FF00})
#define SOGEL_BLUE    ((SogelColor){.value = 0xFF0000FF})
#define SOGEL_YELLOW  ((SogelColor){.value = 0xFFFFFF00})
#define SOGEL_CYAN    ((SogelColor){.value = 0xFF00FFFF})
#define SOGEL_MAGENTA ((SogelColor){.value = 0xFFFF00FF})

typedef struct SogelCell {
  char       ch;
  SogelColor fg;
  SogelColor bg;
} SogelCell;

struct Object {
  ObjectUpdateFn *update;
  ObjectDrawFn   *draw;
};

typedef struct TermCoords {
  int32_t x;
  int32_t y;
} TermCoords;

typedef struct SogelTimer {
  uint32_t interval_ms;
  uint64_t last_time;
} SogelTimer;

typedef enum SogelEventType {
  SOGEL_EVENT_NONE = 0,

  SOGEL_EVENT_QUIT,
  SOGEL_EVENT_RESIZE,

  SOGEL_EVENT_KEY_DOWN,
  SOGEL_EVENT_KEY_UP,

  SOGEL_EVENT_CHAR,

  SOGEL_EVENT_MOUSE_MOVE,
  SOGEL_EVENT_MOUSE_DOWN,
  SOGEL_EVENT_MOUSE_UP,
  SOGEL_EVENT_MOUSE_SCROLL,

  SOGEL_EVENT_FOCUS_GAINED,
  SOGEL_EVENT_FOCUS_LOST,

  SOGEL_EVENT_USER = 100,
} SogelEventType;

typedef struct SogelEvent {
  SogelEventType type;
  uint8_t        modifiers;

  union {
    struct {
      uint16_t key;
    } key;
    struct {
      uint32_t codepoint;
    } character;
    struct {
      uint16_t width;
      uint16_t height;
    } resize;
    struct {
      int16_t x;
      int16_t y;
      uint8_t button;
      int8_t  scroll;
    } mouse;
    struct {
      uint32_t code;
      void    *data1;
      void    *data2;
    } user;
  };
} SogelEvent;

#define SOGEL_MAX_KEY 512

typedef struct SogelButton {
  bool    down;
  bool    pressed;
  bool    released;
  uint8_t modifiers;
} SogelButton;

typedef struct SogelKeyboard {
  SogelButton keys[SOGEL_MAX_KEY];
} SogelKeyboard;

typedef struct SogelMouse {
  int16_t x;
  int16_t y;
  uint8_t down;
  uint8_t pressed;
  uint8_t released;
  int8_t  scroll;
} SogelMouse;

typedef struct SogelWindow {
  uint16_t width;
  uint16_t height;
  bool     focused;
  bool     resized;
} SogelWindow;

// Lifecycle
SOGEL_DEF void       sogel_init(uint32_t fps);
SOGEL_DEF void       sogel_deinit(void);
// Configuration
SOGEL_DEF void       sogel_set_fps(uint32_t fps);
SOGEL_DEF uint32_t   sogel_get_fps(void);
SOGEL_DEF uint64_t   sogel_get_frame_delay_us(void);
SOGEL_DEF uint64_t   sogel_get_frame_delta_ms(void);
SOGEL_DEF void       sogel_set_size(uint16_t width, uint16_t height);
SOGEL_DEF uint16_t   sogel_get_width(void);
SOGEL_DEF uint16_t   sogel_get_height(void);
// Terminal specific
SOGEL_DEF void       sogel_hide_cursor(void);
SOGEL_DEF void       sogel_show_cursor(void);
SOGEL_DEF void       sogel_clear(void);
SOGEL_DEF void       sogel_set_clear_color(SogelColor color);
SOGEL_DEF void       sogel_set_color(SogelColor fg, SogelColor bg);
// Drawing buffer
SOGEL_DEF void       sogel_clear_term(void);
SOGEL_DEF SogelCell *sogel_at(uint16_t x, uint16_t y);
SOGEL_DEF void       sogel_draw_char(int32_t x, int32_t y, char ch);
SOGEL_DEF void       sogel_draw_text(int32_t x, int32_t y, const char *text, size_t len);
SOGEL_DEF void       sogel_draw_textf(int32_t x, int32_t y, const char *fmt, ...);
// Object management
SOGEL_DEF void       sogel_add_object(Object *obj);
// Game loop
SOGEL_DEF void       sogel_begin_frame(void);
SOGEL_DEF void       sogel_end_frame(void);
SOGEL_DEF void       sogel_update(void);
SOGEL_DEF void       sogel_draw(void);
SOGEL_DEF uint64_t   sogel_get_time_ms(void);
SOGEL_DEF void       sogel_sleep_us(uint64_t microseconds);
SOGEL_DEF void       sogel_render(void);
SOGEL_DEF bool       sogel_timer_elapsed(SogelTimer *t);
// Event system
SOGEL_DEF void       sogel_poll_events(void);
SOGEL_DEF bool       sogel_next_event(SogelEvent *event);
SOGEL_DEF bool       sogel_push_user_event(uint32_t code, void *data1, void *data2);
SOGEL_DEF bool       sogel_is_key_down(uint16_t key);
SOGEL_DEF bool       sogel_is_key_pressed(uint16_t key);
SOGEL_DEF bool       sogel_is_key_released(uint16_t key);
SOGEL_DEF int16_t    sogel_get_mouse_x(void);
SOGEL_DEF int16_t    sogel_get_mouse_y(void);
SOGEL_DEF bool       sogel_is_mouse_down(uint8_t button);
SOGEL_DEF bool       sogel_is_mouse_pressed(uint8_t button);
SOGEL_DEF bool       sogel_is_mouse_released(uint8_t button);
SOGEL_DEF int8_t     sogel_get_mouse_scroll(void);
SOGEL_DEF bool       sogel_is_mouse_down_any(uint8_t mask);
SOGEL_DEF bool       sogel_is_mouse_down_all(uint8_t mask);
SOGEL_DEF bool       sogel_is_focused(void);
SOGEL_DEF bool       sogel_is_resized(void);

SOGEL_DEF const SogelKeyboard *sogel_get_keyboard(void);
SOGEL_DEF const SogelMouse    *sogel_get_mouse(void);
SOGEL_DEF const SogelWindow   *sogel_get_window(void);

// Colors
// Accept 0xRRGGBB or 0xAARRGGBB. RGB defaults to opaque. SOGEL_DEFAULT uses the terminal foreground or the clear background.
SOGEL_DEF SogelColor sogel_color(uint32_t color);

#ifdef SOGEL_IMPLEMENTATION

#include <errno.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef SOGEL_PLATFORM_UNIX
#include <fcntl.h>
#include <signal.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <termios.h>

typedef struct termios TermState;
#else
#error Your platfor is not supported yet
#endif

static SogelKeyboard sogel_keyboard = {0};
static SogelMouse    sogel_mouse    = {0};
static SogelWindow   sogel_window   = {.width = 80, .height = 24, .focused = false, .resized = false};

static uint32_t sogel_fps            = 60;
static uint64_t sogel_frame_delay_us = 16667;

static SogelCell *sogel_buffer      = NULL;
static SogelColor sogel_fg          = {0};
static SogelColor sogel_bg          = {0};
static SogelColor sogel_clear_color = {0};

static Object *sogel_objects[SOGEL_MAX_OBJECTS] = {NULL};
static size_t  sogel_objects_count              = 0;

// Traditional terminals report presses and repeats, but no key releases.
static bool sogel_terminal_keys[SOGEL_MAX_KEY] = {false};

static uint32_t sogel_codepoint = 0;
static uint32_t sogel_utf8_min  = 0;
static uint8_t  sogel_utf8_left = 0;
static uint8_t  sogel_utf8_mods = 0;

static char     sogel_escape[32] = {0};
static size_t   sogel_escape_len = 0;
static uint64_t sogel_escape_ms  = 0;

static SogelEvent sogel_events[SOGEL_MAX_EVENTS] = {{0}};
static uint16_t   sogel_event_head               = 0;
static uint16_t   sogel_event_tail               = 0;

static uint64_t sogel_get_time_us(void);

static uint64_t sogel_frame_start_us = 0;
static uint64_t sogel_last_tick      = 0;
static uint64_t sogel_frame_delta_ms = 0;

static TermState sogel_orig_termios  = {0};
static bool      sogel_termios_saved = false;

static int              sogel_orig_flags    = 0;
static struct sigaction sogel_orig_sigwinch = {0};

static volatile sig_atomic_t sogel_terminal_resized = 0;
static uint64_t              sogel_last_resize_ms   = 0;

static inline const char *sogel_event_name(SogelEventType type) {
  static const char *names[] = {
    [SOGEL_EVENT_NONE]         = "NONE",
    [SOGEL_EVENT_QUIT]         = "QUIT",
    [SOGEL_EVENT_RESIZE]       = "RESIZE",
    [SOGEL_EVENT_KEY_DOWN]     = "KEY_DOWN",
    [SOGEL_EVENT_KEY_UP]       = "KEY_UP",
    [SOGEL_EVENT_CHAR]         = "CHAR",
    [SOGEL_EVENT_MOUSE_MOVE]   = "MOUSE_MOVE",
    [SOGEL_EVENT_MOUSE_DOWN]   = "MOUSE_DOWN",
    [SOGEL_EVENT_MOUSE_UP]     = "MOUSE_UP",
    [SOGEL_EVENT_MOUSE_SCROLL] = "MOUSE_SCROLL",
    [SOGEL_EVENT_FOCUS_GAINED] = "FOCUS_GAINED",
    [SOGEL_EVENT_FOCUS_LOST]   = "FOCUS_LOST",
    [SOGEL_EVENT_USER]         = "USER",
  };

  if (type >= 0 && type < (SogelEventType)(sizeof(names) / sizeof(names[0]))) {
    return names[type];
  }

  return "UNKNOWN";
}

static void sogel_terminal_restore(void) {
#if SOGEL_BACKEND == SOGEL_BACKEND_TERMINAL && defined(SOGEL_PLATFORM_UNIX)
  if (!sogel_termios_saved) {
    return;
  }

  sigaction(SIGWINCH, &sogel_orig_sigwinch, NULL);
  fcntl(STDIN_FILENO, F_SETFL, sogel_orig_flags);
  tcsetattr(STDIN_FILENO, TCSANOW, &sogel_orig_termios);
  sogel_termios_saved = false;

  printf(SOGEL_ANSI_COLOR_RESET);
  printf(SOGEL_ANSI_MOUSE_TRACK_OFF);
  printf(SOGEL_ANSI_FOCUS_OFF);
  printf(SOGEL_ANSI_SGR_OFF);
  printf(SOGEL_ANSI_CURSOR_SHOW);
  printf(SOGEL_ANSI_ALT_OFF);
  fflush(stdout);
#else
#error "sogel_terminal_restore" is not supported on your platform yet
#endif
}

static void sogel_terminal_enable_raw(void) {
#if SOGEL_BACKEND == SOGEL_BACKEND_TERMINAL && defined(SOGEL_PLATFORM_UNIX)
  if (!sogel_termios_saved) {
    int32_t rc = tcgetattr(STDIN_FILENO, &sogel_orig_termios);
    SOGEL_ASSERT(rc == 0, "tcgetattr failed – cannot save terminal settings");

    sogel_orig_flags = fcntl(STDIN_FILENO, F_GETFL, 0);
    SOGEL_ASSERT(sogel_orig_flags != -1, "fcntl F_GETFL failed");

    rc = sigaction(SIGWINCH, NULL, &sogel_orig_sigwinch);
    SOGEL_ASSERT(rc == 0, "Failed to save SIGWINCH handler");

    static bool registered = false;

    if (!registered) {
      rc = atexit(sogel_terminal_restore);
      SOGEL_ASSERT(rc == 0, "Failed to register terminal cleanup");
      registered = true;
    }

    sogel_termios_saved = true;
    SOGEL_LOG_DEBUG("Terminal settings are saved");

    printf(SOGEL_ANSI_ALT_ON);
    printf(SOGEL_ANSI_MOUSE_TRACK_ON);
    printf(SOGEL_ANSI_SGR_ON);
    printf(SOGEL_ANSI_FOCUS_ON);
    fflush(stdout);
  }

  struct termios raw = sogel_orig_termios;
  raw.c_lflag &= ~(ICANON | ECHO);

  int32_t rc = tcsetattr(STDIN_FILENO, TCSANOW, &raw);
  SOGEL_ASSERT(rc == 0, "tcsetattr failed");

  rc = fcntl(STDIN_FILENO, F_SETFL, sogel_orig_flags | O_NONBLOCK);
  SOGEL_ASSERT(rc == 0, "fcntl F_SETFL failed");

  SOGEL_LOG_DEBUG("Raw input mode enabled");
#else
#error "sogel_terminal_enable_raw" is not supported on your platform yet
#endif
}

static void sogel_sigwinch_handler(int sig) {
#if SOGEL_BACKEND == SOGEL_BACKEND_TERMINAL && defined(SOGEL_PLATFORM_UNIX)
  (void)sig;
  sogel_terminal_resized = true;
#else
#error "sogel_sigwinch_handler" is not supported on your platform yet
#endif
}

static bool sogel_push_event(const SogelEvent *event) {
  uint32_t next = (sogel_event_tail + 1) % SOGEL_MAX_EVENTS;

  if (next == sogel_event_head) {
    SOGEL_LOG_WARN("Event queue overflow - event dropped");
    return false;
  }

  sogel_events[sogel_event_tail] = *event;
  sogel_event_tail               = next;

  SOGEL_LOG_TRACE("Event pushed: %s", sogel_event_name(event->type));
  return true;
}

static bool sogel_process_event(const SogelEvent *event) {
  // Update state even when the queue is full.
  switch (event->type) {
    case SOGEL_EVENT_RESIZE:
      sogel_set_size(event->resize.width, event->resize.height);
      break;

    case SOGEL_EVENT_FOCUS_GAINED:
      sogel_window.focused = true;
      break;

    case SOGEL_EVENT_FOCUS_LOST:
      sogel_window.focused = false;
      sogel_mouse.released |= sogel_mouse.down;
      sogel_mouse.down = 0;

      for (uint16_t k = 0; k < SOGEL_MAX_KEY; k++) {
        if (sogel_keyboard.keys[k].down) {
          SogelEvent up = {.type = SOGEL_EVENT_KEY_UP, .modifiers = sogel_keyboard.keys[k].modifiers, .key.key = k};
          sogel_process_event(&up);
        }
      }

      break;

    case SOGEL_EVENT_KEY_DOWN:
    case SOGEL_EVENT_KEY_UP:   {
      if (event->key.key >= SOGEL_MAX_KEY) {
        return false;
      }

      SogelButton *key  = &sogel_keyboard.keys[event->key.key];
      bool         down = event->type == SOGEL_EVENT_KEY_DOWN;

      if (down != key->down) {
        key->pressed |= down;
        key->released |= !down;
        key->down = down;
      }

      key->modifiers = event->modifiers;
      break;
    }

    case SOGEL_EVENT_MOUSE_MOVE:
    case SOGEL_EVENT_MOUSE_DOWN:
    case SOGEL_EVENT_MOUSE_UP:
    case SOGEL_EVENT_MOUSE_SCROLL: {
      sogel_mouse.x = event->mouse.x;
      sogel_mouse.y = event->mouse.y;

      uint8_t button = event->mouse.button;

      if (event->type == SOGEL_EVENT_MOUSE_DOWN) {
        sogel_mouse.pressed |= button & ~sogel_mouse.down;
        sogel_mouse.down |= button;
      } else if (event->type == SOGEL_EVENT_MOUSE_UP) {
        sogel_mouse.released |= button & sogel_mouse.down;
        sogel_mouse.down &= ~button;
      } else if (event->type == SOGEL_EVENT_MOUSE_SCROLL) {
        int scroll = sogel_mouse.scroll + event->mouse.scroll;

        if (scroll > INT8_MAX) scroll = INT8_MAX;
        if (scroll < INT8_MIN) scroll = INT8_MIN;

        sogel_mouse.scroll = (int8_t)scroll;
      }

      break;
    }

    default:
      break;
  }

  return sogel_push_event(event);
}

static void sogel_resize_buffer(uint16_t width, uint16_t height) {
  size_t     new_size   = (size_t)width * height;
  SogelCell *new_buffer = realloc(sogel_buffer, new_size * sizeof(*new_buffer));

  SOGEL_ASSERT(new_buffer != NULL, "Failed to allocate framebuffer");

  sogel_buffer = new_buffer;
}

static bool sogel_update_terminal_size(void) {
#ifdef SOGEL_PLATFORM_UNIX
  struct winsize ws;

  if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == -1 || ws.ws_col == 0 || ws.ws_row == 0) {
    return false;
  }

  SogelEvent e = {
    .type = SOGEL_EVENT_RESIZE,
  };

  e.resize.width  = ws.ws_col;
  e.resize.height = ws.ws_row;

  sogel_process_event(&e);

  return true;
#endif
}

static void sogel_parse_mouse_event(const char *seq) {
  int  b, x, y;
  char type;

  if (sscanf(seq, "\033[<%3d;%5d;%5d%c", &b, &x, &y, &type) != 4) {
    return;
  }

  SogelEvent e = {0};

  if (
    (type != 'M' && type != 'm') ||
    b < 0 || b >= 128 ||
    x < 1 || y < 1 || x > 32768 || y > 32768
  ) {
    return;
  }

  e.mouse.x = (int16_t)(x - 1);
  e.mouse.y = (int16_t)(y - 1);

  e.modifiers    = (b >> 2) & 7;
  uint8_t button = b & 3;

  if (b & 64) {
    // Wheel reports have no matching release.
    if (button > 1 || type == 'm') {
      return;
    }

    e.type         = SOGEL_EVENT_MOUSE_SCROLL;
    e.mouse.scroll = button == 0 ? 1 : -1;
  } else {
    e.mouse.button = button == 3 ? 0 : (1u << button);

    if (b & 32) {
      e.type = SOGEL_EVENT_MOUSE_MOVE;
    } else if (type == SOGEL_ANSI_MOUSE_PRESS) {
      e.type = SOGEL_EVENT_MOUSE_DOWN;
    } else {
      e.type = SOGEL_EVENT_MOUSE_UP;
    }
  }

  sogel_process_event(&e);
}

static void sogel_press_key(uint16_t key, uint8_t modifiers) {
  sogel_terminal_keys[key] = true;

  SogelEvent e = {.type = SOGEL_EVENT_KEY_DOWN, .modifiers = modifiers, .key.key = key};
  sogel_process_event(&e);
}

static void sogel_parse_escape(const char *seq) {
  if (seq[1] == '[' && seq[2] == '<') {
    sogel_parse_mouse_event(seq);
    return;
  }

  if (strcmp(seq, "\033[I") == 0 || strcmp(seq, "\033[O") == 0) {
    bool gained = seq[2] == 'I';

    SogelEvent e = {.type = gained ? SOGEL_EVENT_FOCUS_GAINED : SOGEL_EVENT_FOCUS_LOST};
    sogel_process_event(&e);
    return;
  }

  // xterm encodes modifiers as one plus the Shift, Alt and Ctrl bits.
  unsigned number = 1;
  unsigned mods   = 1;
  char     final  = seq[2];

  if (seq[3]) {
    int used = 0;

    if (
      sscanf(seq + 2, "%3u;%2u%c%n", &number, &mods, &final, &used) != 3 &&
      sscanf(seq + 2, "%3u%c%n", &number, &final, &used) != 2
    ) {
      return;
    }

    if (seq[2 + used] || mods < 1 || mods > 8) {
      return;
    }
  }

  uint16_t key;

  if (final == '~') {
    static const uint16_t keys[] = {
      [1]  = SOGEL_KEY_HOME,
      [2]  = SOGEL_KEY_INSERT,
      [3]  = SOGEL_KEY_DELETE,
      [4]  = SOGEL_KEY_END,
      [5]  = SOGEL_KEY_PAGE_UP,
      [6]  = SOGEL_KEY_PAGE_DOWN,
      [7]  = SOGEL_KEY_HOME,
      [8]  = SOGEL_KEY_END,
      [11] = SOGEL_KEY_F1,
      [12] = SOGEL_KEY_F2,
      [13] = SOGEL_KEY_F3,
      [14] = SOGEL_KEY_F4,
      [15] = SOGEL_KEY_F5,
      [17] = SOGEL_KEY_F6,
      [18] = SOGEL_KEY_F7,
      [19] = SOGEL_KEY_F8,
      [20] = SOGEL_KEY_F9,
      [21] = SOGEL_KEY_F10,
      [23] = SOGEL_KEY_F11,
      [24] = SOGEL_KEY_F12,
    };

    if (number >= sizeof(keys) / sizeof(keys[0]) || !keys[number]) {
      return;
    }

    key = keys[number];
  } else {
    if (number != 1) {
      return;
    }

    switch (final) {
      case 'A': key = SOGEL_KEY_UP; break;
      case 'B': key = SOGEL_KEY_DOWN; break;
      case 'C': key = SOGEL_KEY_RIGHT; break;
      case 'D': key = SOGEL_KEY_LEFT; break;
      case 'H': key = SOGEL_KEY_HOME; break;
      case 'F': key = SOGEL_KEY_END; break;
      case 'P': key = SOGEL_KEY_F1; break;
      case 'Q': key = SOGEL_KEY_F2; break;
      case 'R': key = SOGEL_KEY_F3; break;
      case 'S': key = SOGEL_KEY_F4; break;
      case 'Z':
        key  = SOGEL_KEY_TAB;
        mods = 2;
        break;
      default: return;
    }
  }

  sogel_press_key(key, (uint8_t)(mods - 1));
}

static void sogel_emit_char(uint32_t codepoint, uint8_t modifiers) {
  SogelEvent e = {.type = SOGEL_EVENT_CHAR, .modifiers = modifiers, .character.codepoint = codepoint};
  sogel_process_event(&e);
}

static void sogel_input_char(uint8_t ch, uint8_t modifiers) {
  if (sogel_utf8_left) {
    sogel_codepoint = (sogel_codepoint << 6) | (ch & 0x3F);

    if (--sogel_utf8_left == 0) {
      if (
        sogel_codepoint < sogel_utf8_min || sogel_codepoint > 0x10FFFF ||
        (sogel_codepoint >= 0xD800 && sogel_codepoint <= 0xDFFF)
      ) {
        sogel_codepoint = 0xFFFD;
      }

      sogel_emit_char(sogel_codepoint, sogel_utf8_mods);
    }

    return;
  }

  if (ch >= 0x80) {
    if (ch < 0xC2 || ch > 0xF4) {
      sogel_emit_char(0xFFFD, modifiers);
      return;
    }

    sogel_utf8_mods = modifiers;

    if (ch < 0xE0) {
      sogel_utf8_left = 1;
      sogel_utf8_min  = 0x80;
      sogel_codepoint = ch & 0x1F;
    } else if (ch < 0xF0) {
      sogel_utf8_left = 2;
      sogel_utf8_min  = 0x800;
      sogel_codepoint = ch & 0x0F;
    } else {
      sogel_utf8_left = 3;
      sogel_utf8_min  = 0x10000;
      sogel_codepoint = ch & 0x07;
    }

    return;
  }

  uint16_t key = ch;

  if (ch >= 'a' && ch <= 'z') {
    key = ch - 'a' + 'A';
  } else if (ch == 127) {
    key = SOGEL_KEY_BACKSPACE;
  } else if (ch >= 1 && ch <= 26 && ch != '\b' && ch != '\t' && ch != '\n' && ch != '\r') {
    key = 'A' + ch - 1;
    modifiers |= SOGEL_MOD_CTRL;
  }

  sogel_press_key(key, modifiers);
  sogel_emit_char(ch, modifiers);
}

static void sogel_process_input_buffer(const uint8_t *buf, size_t n) {
  for (size_t i = 0; i < n; i++) {
    uint8_t ch = buf[i];

    if (sogel_utf8_left && (ch & 0xC0) != 0x80) {
      sogel_emit_char(0xFFFD, sogel_utf8_mods);
      sogel_utf8_left = 0;
    }

    if (sogel_escape_len == 1 && ch != '[' && ch != 'O') {
      sogel_escape_len = 0;

      if (ch != SOGEL_ANSI_ESC) {
        sogel_input_char(ch, SOGEL_MOD_ALT);
        continue;
      }

      sogel_press_key(SOGEL_KEY_ESC, 0);
    }

    if (ch == SOGEL_ANSI_ESC) {
      sogel_escape[0]  = ch;
      sogel_escape_len = 1;
      sogel_escape_ms  = sogel_get_time_ms();
      continue;
    }

    if (sogel_escape_len > 0) {
      if (sogel_escape_len < sizeof(sogel_escape) - 1) {
        sogel_escape[sogel_escape_len++] = ch;
      }

      // CSI and SS3 end with a byte in the range 0x40..0x7e.
      if (sogel_escape_len > 2 && ch >= 0x40 && ch <= 0x7e) {
        if (sogel_escape_len < sizeof(sogel_escape) - 1) {
          sogel_escape[sogel_escape_len] = '\0';
          sogel_parse_escape(sogel_escape);
        }

        sogel_escape_len = 0;
      }

      continue;
    }

    sogel_input_char(ch, 0);
  }
}

static void sogel_terminal_generate_key_up_events(void) {
  for (uint16_t k = 0; k < SOGEL_MAX_KEY; k++) {
    if (sogel_keyboard.keys[k].down && !sogel_terminal_keys[k]) {
      SogelEvent e = {.type = SOGEL_EVENT_KEY_UP, .modifiers = sogel_keyboard.keys[k].modifiers, .key.key = k};
      sogel_process_event(&e);
    }
  }
}

SOGEL_DEF void sogel_init(uint32_t fps) {
  // Assume focus until the terminal reports otherwise.
  sogel_window.focused = true;
  sogel_set_fps(fps);
  SOGEL_LOG_INFO("Sogel initialising (backend %d)", SOGEL_BACKEND);

#if SOGEL_BACKEND == SOGEL_BACKEND_TERMINAL
#ifdef SOGEL_PLATFORM_UNIX
  sogel_terminal_enable_raw();
  sogel_clear_term();
  sogel_hide_cursor();

  struct sigaction action = {0};
  action.sa_handler       = sogel_sigwinch_handler;
  action.sa_flags         = SA_RESTART;
  sigemptyset(&action.sa_mask);

  int rc = sigaction(SIGWINCH, &action, NULL);
  SOGEL_ASSERT(rc == 0, "Failed to install SIGWINCH handler");

  if (!sogel_update_terminal_size()) {
    sogel_set_size(sogel_window.width, sogel_window.height);
  }
#else
#error "sogel_init: platform input init not implemented"
#endif  // SOGEL_PLATFORM_UNIX
#endif  // SOGEL_BACKEND_TERMINAL

  sogel_last_tick = sogel_get_time_ms();
  SOGEL_LOG_DEBUG("Init complete (clock initialised)");
}

SOGEL_DEF void sogel_deinit(void) {
  SOGEL_LOG_INFO("Sogel shutting down");

#if SOGEL_BACKEND == SOGEL_BACKEND_TERMINAL && defined(SOGEL_PLATFORM_UNIX)
  sogel_terminal_restore();
  sogel_terminal_resized = 0;
  sogel_last_resize_ms   = 0;
#endif

  free(sogel_buffer);
  sogel_buffer = NULL;
  sogel_set_color(SOGEL_DEFAULT, SOGEL_DEFAULT);
  sogel_set_clear_color(SOGEL_DEFAULT);

  sogel_objects_count = 0;
  sogel_event_head    = 0;
  sogel_event_tail    = 0;
  sogel_escape_len    = 0;
  sogel_utf8_left     = 0;

  sogel_keyboard       = (SogelKeyboard){0};
  sogel_mouse          = (SogelMouse){0};
  sogel_window.focused = false;
  sogel_window.resized = false;
  memset(sogel_terminal_keys, 0, sizeof(sogel_terminal_keys));

  sogel_frame_start_us = 0;
  sogel_frame_delta_ms = 0;

  SOGEL_LOG_DEBUG("Deinit complete");
}

SOGEL_DEF void sogel_set_fps(uint32_t fps) {
  SOGEL_ASSERT(fps > 0, "FPS must be greater than 0");
  sogel_fps            = fps;
  sogel_frame_delay_us = UINT64_C(1000000) / fps;
  SOGEL_LOG_DEBUG("FPS set to %u (frame delay %lu us)", fps, sogel_frame_delay_us);
}

SOGEL_DEF uint32_t sogel_get_fps(void) {
  return sogel_fps;
}

SOGEL_DEF uint64_t sogel_get_frame_delay_us(void) {
  return sogel_frame_delay_us;
}

SOGEL_DEF uint64_t sogel_get_frame_delta_ms(void) {
  return sogel_frame_delta_ms;
}

SOGEL_DEF void sogel_set_size(uint16_t width, uint16_t height) {
  SOGEL_ASSERT(width > 0 && height > 0, "Width and height must be greater than 0");

  if (sogel_window.width != width || sogel_window.height != height) {
    sogel_window.resized = true;
  }

  sogel_window.width  = width;
  sogel_window.height = height;

  sogel_resize_buffer(width, height);

  sogel_clear();
  SOGEL_LOG_DEBUG("Window size set to %ux%u", width, height);
}

SOGEL_DEF uint16_t sogel_get_width(void) {
  return sogel_window.width;
}

SOGEL_DEF uint16_t sogel_get_height(void) {
  return sogel_window.height;
}

SOGEL_DEF const SogelKeyboard *sogel_get_keyboard(void) {
  return &sogel_keyboard;
}

SOGEL_DEF const SogelMouse *sogel_get_mouse(void) {
  return &sogel_mouse;
}

SOGEL_DEF const SogelWindow *sogel_get_window(void) {
  return &sogel_window;
}

SOGEL_DEF bool sogel_is_focused(void) {
  return sogel_window.focused;
}

SOGEL_DEF bool sogel_is_resized(void) {
  return sogel_window.resized;
}

SOGEL_DEF void sogel_hide_cursor(void) {
#if SOGEL_BACKEND == SOGEL_BACKEND_TERMINAL && defined(SOGEL_PLATFORM_UNIX)
  printf(SOGEL_ANSI_CURSOR_HIDE);
  fflush(stdout);
  SOGEL_LOG_DEBUG("Cursor hidden");
#else
#error "sogel_hide_cursor" is not defined for your platform yet
#endif
}

SOGEL_DEF void sogel_show_cursor(void) {
#if SOGEL_BACKEND == SOGEL_BACKEND_TERMINAL && defined(SOGEL_PLATFORM_UNIX)
  printf(SOGEL_ANSI_CURSOR_SHOW);
  fflush(stdout);
  SOGEL_LOG_DEBUG("Cursor shown");
#else
#error "sogel_show_cursor" is not defined for your platform yet
#endif
}

SOGEL_DEF void sogel_clear_term(void) {
#if SOGEL_BACKEND == SOGEL_BACKEND_TERMINAL && defined(SOGEL_PLATFORM_UNIX)
  printf(SOGEL_ANSI_CLEAR_SCREEN);
  fflush(stdout);
  SOGEL_LOG_DEBUG("Terminal was cleared");
#else
#error "sogel_clear_term" is not defined for your platform yet
#endif
}

SOGEL_DEF void sogel_set_clear_color(SogelColor color) {
  sogel_clear_color = color;
}

SOGEL_DEF void sogel_set_color(SogelColor fg, SogelColor bg) {
  sogel_fg = fg;
  sogel_bg = bg;
}

SOGEL_DEF void sogel_clear(void) {
  for (size_t i = 0; i < (size_t)sogel_window.width * sogel_window.height; i++) {
    sogel_buffer[i] = (SogelCell){' ', SOGEL_DEFAULT, sogel_clear_color};
  }

  SOGEL_LOG_TRACE("Buffer cleared (%ux%u)", sogel_window.width, sogel_window.height);
}

SOGEL_DEF SogelCell *sogel_at(uint16_t x, uint16_t y) {
  SOGEL_ASSERT(x < sogel_window.width && y < sogel_window.height, "Coordinates out of bounds");
  return &sogel_buffer[(size_t)y * sogel_window.width + x];
}

SOGEL_DEF void sogel_draw_char(int32_t x, int32_t y, char ch) {
  if (x >= 0 && y >= 0 && x < sogel_window.width && y < sogel_window.height) {
    *sogel_at(x, y) = (SogelCell){ch, sogel_fg, sogel_bg};
  }
}

SOGEL_DEF void sogel_draw_text(int32_t x, int32_t y, const char *text, size_t len) {
  if (x >= sogel_window.width || y < 0 || y >= sogel_window.height) {
    return;
  }

  SogelCell *row = sogel_at(0, y);

  for (size_t i = 0; i < len && x < sogel_window.width && text[i] != '\0'; i++, x++) {
    if (x >= 0) {
      row[x] = (SogelCell){text[i], sogel_fg, sogel_bg};
    }
  }
}

SOGEL_DEF void sogel_draw_textf(int32_t x, int32_t y, const char *fmt, ...) {
  char    buf[SOGEL_MAX_WIDTH + 1];
  va_list args;

  va_start(args, fmt);
  int len = vsnprintf(buf, sizeof(buf), fmt, args);
  va_end(args);

  if (len > 0) {
    sogel_draw_text(x, y, buf, (size_t)len);
  }
}

SOGEL_DEF void sogel_add_object(Object *obj) {
  SOGEL_ASSERT(obj != NULL, "Object must not be NULL");

  if (sogel_objects_count < SOGEL_MAX_OBJECTS) {
    SOGEL_LOG_DEBUG("Object added (total: %zu)", sogel_objects_count);
    sogel_objects[sogel_objects_count++] = obj;
  } else {
    SOGEL_LOG_ERROR("Cannot add object – max objects %d reached", SOGEL_MAX_OBJECTS);
  }
}

static void sogel_update_delta(uint64_t now_ms) {
  sogel_frame_delta_ms = now_ms - sogel_last_tick;
  sogel_last_tick      = now_ms;
}

SOGEL_DEF void sogel_begin_frame(void) {
  sogel_frame_start_us = sogel_get_time_us();
  sogel_update_delta(sogel_frame_start_us / 1000);
  sogel_poll_events();
  sogel_clear();
}

SOGEL_DEF void sogel_end_frame(void) {
  sogel_render();

  uint64_t elapsed     = sogel_get_time_us() - sogel_frame_start_us;
  sogel_frame_start_us = 0;

  if (elapsed < sogel_frame_delay_us) {
    sogel_sleep_us(sogel_frame_delay_us - elapsed);
  }
}

SOGEL_DEF void sogel_update(void) {
  if (!sogel_frame_start_us) {
    sogel_update_delta(sogel_get_time_ms());
  }

  for (size_t i = 0; i < sogel_objects_count; i++) {
    Object *obj = sogel_objects[i];

    if (obj->update) {
      obj->update(obj, sogel_frame_delta_ms);
      SOGEL_LOG_TRACE("Object %zu update() called", i);
    }
  }
}

SOGEL_DEF void sogel_draw(void) {
  for (size_t i = 0; i < sogel_objects_count; i++) {
    Object *obj = sogel_objects[i];

    if (obj->draw) {
      obj->draw(obj, sogel_frame_delta_ms);
      SOGEL_LOG_TRACE("Object %zu draw() called", i);
    }
  }
}

// Platform-specific

static uint64_t sogel_get_time_us(void) {
  struct timespec ts;
  int             rc = clock_gettime(CLOCK_MONOTONIC, &ts);
  SOGEL_ASSERT(rc == 0, "clock_gettime failed");

  return (uint64_t)ts.tv_sec * UINT64_C(1000000) + (uint64_t)ts.tv_nsec / 1000;
}

SOGEL_DEF uint64_t sogel_get_time_ms(void) {
  return sogel_get_time_us() / 1000;
}

SOGEL_DEF void sogel_sleep_us(uint64_t microseconds) {
  SOGEL_LOG_TRACE("Sleeping for %lu us", microseconds);
#ifdef SOGEL_PLATFORM_UNIX
  struct timespec delay = {
    .tv_sec  = (time_t)(microseconds / 1000000),
    .tv_nsec = (long)(microseconds % 1000000) * 1000,
  };

  while (nanosleep(&delay, &delay) == -1 && errno == EINTR) {
  }
#else
#error "sogel_sleep_us" is not implemented for your system yet
#endif
}

static void sogel_terminal_emit_rgb(int channel, SogelColor color) {
  if (color.value == SOGEL_DEFAULT.value) {
    fputs(channel == 38 ? "\033[39m" : "\033[49m", stdout);
    return;
  }

  printf("\033[%d;2;%u;%u;%um", channel, (unsigned)color.r, (unsigned)color.g, (unsigned)color.b);
}

SOGEL_DEF void sogel_render(void) {
#if SOGEL_BACKEND == SOGEL_BACKEND_TERMINAL
  SOGEL_LOG_DEBUG("Rendering frame (%ux%u)", sogel_window.width, sogel_window.height);

  SogelColor fg = SOGEL_DEFAULT;
  SogelColor bg = SOGEL_DEFAULT;

  fputs(SOGEL_ANSI_HOME, stdout);

  for (uint16_t y = 0; y < sogel_window.height; y++) {
    const SogelCell *row = sogel_at(0, y);

    for (uint16_t x = 0; x < sogel_window.width; x++) {
      if (row[x].fg.value != fg.value) {
        fg = row[x].fg;
        sogel_terminal_emit_rgb(38, fg);
      }

      SogelColor cell_bg = row[x].bg;

      if (cell_bg.value == SOGEL_DEFAULT.value) {
        cell_bg = sogel_clear_color;
      }

      if (cell_bg.value != bg.value) {
        bg = cell_bg;
        sogel_terminal_emit_rgb(48, bg);
      }

      fputc(row[x].ch, stdout);
    }

    if (y + 1 < sogel_window.height) {
      fputc('\n', stdout);
    }
  }

  if (fg.value != SOGEL_DEFAULT.value || bg.value != SOGEL_DEFAULT.value) {
    fputs(SOGEL_ANSI_COLOR_RESET, stdout);
  }

  fflush(stdout);
#else
#error "sogel_render" is not implemented for your platform yet
#endif
}

SOGEL_DEF bool sogel_timer_elapsed(SogelTimer *t) {
  uint64_t now = sogel_get_time_ms();

  if (t->last_time == 0 || t->interval_ms == 0) {
    t->last_time = now;
    return true;
  }

  uint64_t elapsed = now - t->last_time;

  if (elapsed < t->interval_ms) {
    return false;
  }

  // Skip missed ticks but keep the fractional interval.
  t->last_time = now - elapsed % t->interval_ms;
  return true;
}

SOGEL_DEF void sogel_poll_events(void) {
  sogel_window.resized = false;
  sogel_mouse.pressed  = 0;
  sogel_mouse.released = 0;
  sogel_mouse.scroll   = 0;

  for (size_t i = 0; i < SOGEL_MAX_KEY; i++) {
    sogel_keyboard.keys[i].pressed  = false;
    sogel_keyboard.keys[i].released = false;
  }

  memset(sogel_terminal_keys, 0, sizeof(sogel_terminal_keys));

  if (sogel_terminal_resized) {
    uint64_t now = sogel_get_time_ms();

    if (now - sogel_last_resize_ms > SOGEL_RESIZE_DEBOUNCE_MS) {
      sogel_terminal_resized = false;
      sogel_last_resize_ms   = now;
      sogel_update_terminal_size();
    }
  }

#ifdef SOGEL_PLATFORM_UNIX
  SOGEL_ASSERT(sogel_termios_saved, "Input not set up – call sogel_init() first");

  uint8_t buf[SOGEL_INPUT_BUFFER_SIZE];

  for (;;) {
    ssize_t n = read(STDIN_FILENO, buf, sizeof(buf));

    if (n > 0) {
      sogel_process_input_buffer(buf, (size_t)n);
      continue;
    }

    if (n < 0 && errno == EINTR) {
      continue;
    }

    if (n < 0 && errno != EAGAIN && errno != EWOULDBLOCK) {
      SOGEL_LOG_ERROR("read from stdin failed: %s", strerror(errno));
    }

    break;
  }

  if (sogel_escape_len && sogel_get_time_ms() - sogel_escape_ms >= SOGEL_ESCAPE_TIMEOUT_MS) {
    if (sogel_escape_len == 1) {
      sogel_press_key(SOGEL_KEY_ESC, 0);
    }

    sogel_escape_len = 0;
  }

  sogel_terminal_generate_key_up_events();
#else
#error "sogel_poll_events not implemented"
#endif
}

SOGEL_DEF bool sogel_next_event(SogelEvent *event) {
  SOGEL_ASSERT(event != NULL, "Event must not be NULL");

  if (sogel_event_head == sogel_event_tail) {
    return false;
  }

  *event = sogel_events[sogel_event_head];

  sogel_event_head = (sogel_event_head + 1) % SOGEL_MAX_EVENTS;
  return true;
}

SOGEL_DEF bool sogel_push_user_event(uint32_t code, void *data1, void *data2) {
  SogelEvent e = {
    .type = SOGEL_EVENT_USER,
  };

  e.user.code  = code;
  e.user.data1 = data1;
  e.user.data2 = data2;

  return sogel_process_event(&e);
}

SOGEL_DEF bool sogel_is_key_down(uint16_t key) {
  SOGEL_ASSERT(key < SOGEL_MAX_KEY, "Key code out of valid range");
  if (key >= SOGEL_MAX_KEY) return false;
  return sogel_keyboard.keys[key].down;
}

SOGEL_DEF bool sogel_is_key_pressed(uint16_t key) {
  SOGEL_ASSERT(key < SOGEL_MAX_KEY, "Key code out of valid range");
  if (key >= SOGEL_MAX_KEY) return false;
  return sogel_keyboard.keys[key].pressed;
}

SOGEL_DEF bool sogel_is_key_released(uint16_t key) {
  SOGEL_ASSERT(key < SOGEL_MAX_KEY, "Key code out of valid range");
  if (key >= SOGEL_MAX_KEY) return false;
  return sogel_keyboard.keys[key].released;
}

SOGEL_DEF int16_t sogel_get_mouse_x(void) {
  return sogel_mouse.x;
}

SOGEL_DEF int16_t sogel_get_mouse_y(void) {
  return sogel_mouse.y;
}

SOGEL_DEF bool sogel_is_mouse_down(uint8_t button) {
  return sogel_is_mouse_down_any(button);
}

SOGEL_DEF bool sogel_is_mouse_pressed(uint8_t button) {
  return (sogel_mouse.pressed & button) != 0;
}

SOGEL_DEF bool sogel_is_mouse_released(uint8_t button) {
  return (sogel_mouse.released & button) != 0;
}

SOGEL_DEF int8_t sogel_get_mouse_scroll(void) {
  return sogel_mouse.scroll;
}

SOGEL_DEF bool sogel_is_mouse_down_any(uint8_t mask) {
  return (sogel_mouse.down & mask) != 0;
}

SOGEL_DEF bool sogel_is_mouse_down_all(uint8_t mask) {
  return (sogel_mouse.down & mask) == mask;
}

SOGEL_DEF SogelColor sogel_color(uint32_t color) {
  if (color <= 0xFFFFFF) {
    color |= 0xFF000000;
  }

  return (SogelColor){.value = color};
}

#endif  // SOGEL_IMPLEMENTATION
#endif  // SOGEL_H

/*
The MIT License (MIT)

Copyright (c) 2026 Nikita (strongleong) Chulkov nikita_chul@mail.ru

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
 */
