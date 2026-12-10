#pragma once

#include <assert.h>
#include <js.h>

#include "bridging.h"

BARE_WIN_UI_EVENTS(
  bare_win_ui_password_box_listen,
  PasswordBox,
  BARE_WIN_UI_EVENT(PasswordChanged, "passwordChanged")
)

static js_value_t *
bare_win_ui_password_box_init(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  js_value_t *result;

  try {
    result = bare_win_ui__from_object(env, state, PasswordBox());
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

#define BARE_WIN_UI_PASSWORD_BOX_STRING(name, property) \
  static js_value_t * \
  bare_win_ui_password_box_##name(js_env_t *env, js_callback_info_t *info) { \
    int err; \
\
    size_t argc = 2; \
    js_value_t *argv[2]; \
\
    bare_win_ui_state_t *state; \
    err = js_get_callback_info(env, info, &argc, argv, nullptr, (void **) &state); \
    assert(err == 0); \
\
    assert(argc == 1 || argc == 2); \
\
    PasswordBox box = nullptr; \
    if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &box) < 0) return nullptr; \
\
    js_value_t *result = nullptr; \
\
    try { \
      if (argc == 1) { \
        result = bare_win_ui__from_string(env, box.property()); \
      } else { \
        hstring value; \
        if (!bare_win_ui__read_string(env, argv[1], #name, &value)) return nullptr; \
\
        box.property(value); \
      } \
    } catch (hresult_error const &error) { \
      bare_win_ui__throw(env, error); \
\
      return nullptr; \
    } \
\
    return result; \
  }

BARE_WIN_UI_PROPERTY(
  bare_win_ui_password_box_password_reveal_mode,
  PasswordBox,
  bare_win_ui__from_double(env, double(self.PasswordRevealMode())),
  PasswordRevealMode value;
  if (!bare_win_ui__read_enum(env, argv[1], "passwordRevealMode", &value)) return nullptr;

  self.PasswordRevealMode(value);
)

BARE_WIN_UI_PASSWORD_BOX_STRING(password, Password)
BARE_WIN_UI_PASSWORD_BOX_STRING(placeholder_text, PlaceholderText)
#undef BARE_WIN_UI_PASSWORD_BOX_STRING
