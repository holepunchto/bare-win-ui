#pragma once

#include <assert.h>
#include <js.h>

#include "bridging.h"

BARE_WIN_UI_EVENTS(
  bare_win_ui_text_box_listen,
  TextBox,
  BARE_WIN_UI_EVENT(TextChanging, "textChanging")
  BARE_WIN_UI_EVENT(TextChanged, "textChanged")
  BARE_WIN_UI_EVENT(SelectionChanged, "selectionChanged")
)

static js_value_t *
bare_win_ui_text_box_init(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  js_value_t *result;

  try {
    result = bare_win_ui__from_object(env, state, TextBox());
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

#define BARE_WIN_UI_TEXT_BOX_STRING(name, getter, setter) \
  static js_value_t * \
  bare_win_ui_text_box_##name(js_env_t *env, js_callback_info_t *info) { \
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
    TextBox box = nullptr; \
    if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &box) < 0) return nullptr; \
\
    js_value_t *result = nullptr; \
\
    try { \
      if (argc == 1) { \
        result = bare_win_ui__from_string(env, box.getter()); \
      } else { \
        hstring value; \
        if (!bare_win_ui__read_string(env, argv[1], #name, &value)) return nullptr; \
\
        box.setter(value); \
      } \
    } catch (hresult_error const &error) { \
      bare_win_ui__throw(env, error); \
\
      return nullptr; \
    } \
\
    return result; \
  }

#define BARE_WIN_UI_TEXT_BOX_SCALAR(name, getter, setter, type, from, read, cast) \
  static js_value_t * \
  bare_win_ui_text_box_##name(js_env_t *env, js_callback_info_t *info) { \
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
    TextBox box = nullptr; \
    if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &box) < 0) return nullptr; \
\
    js_value_t *result = nullptr; \
\
    try { \
      if (argc == 1) { \
        result = from(env, (type) box.getter()); \
      } else { \
        type value; \
        if (!read(env, argv[1], #name, &value)) return nullptr; \
\
        box.setter(cast value); \
      } \
    } catch (hresult_error const &error) { \
      bare_win_ui__throw(env, error); \
\
      return nullptr; \
    } \
\
    return result; \
  }

BARE_WIN_UI_TEXT_BOX_STRING(text, Text, Text)
BARE_WIN_UI_TEXT_BOX_STRING(placeholder_text, PlaceholderText, PlaceholderText)

BARE_WIN_UI_TEXT_BOX_SCALAR(is_read_only, IsReadOnly, IsReadOnly, bool, bare_win_ui__from_boolean, bare_win_ui__read_bool, )
BARE_WIN_UI_TEXT_BOX_SCALAR(accepts_return, AcceptsReturn, AcceptsReturn, bool, bare_win_ui__from_boolean, bare_win_ui__read_bool, )
BARE_WIN_UI_TEXT_BOX_SCALAR(is_spell_check_enabled, IsSpellCheckEnabled, IsSpellCheckEnabled, bool, bare_win_ui__from_boolean, bare_win_ui__read_bool, )
BARE_WIN_UI_TEXT_BOX_SCALAR(selection_start, SelectionStart, SelectionStart, int32_t, bare_win_ui__from_int32, bare_win_ui__read_int32, )
BARE_WIN_UI_TEXT_BOX_SCALAR(selection_length, SelectionLength, SelectionLength, int32_t, bare_win_ui__from_int32, bare_win_ui__read_int32, )
BARE_WIN_UI_TEXT_BOX_SCALAR(text_wrapping, TextWrapping, TextWrapping, int32_t, bare_win_ui__from_int32, bare_win_ui__read_int32, (TextWrapping))
#undef BARE_WIN_UI_TEXT_BOX_STRING
#undef BARE_WIN_UI_TEXT_BOX_SCALAR

static js_value_t *
bare_win_ui_text_box_placeholder_foreground(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, nullptr, (void **) &state);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  TextBox box = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &box) < 0) return nullptr;

  js_value_t *result = nullptr;

  try {
    if (argc == 1) {
      result = bare_win_ui__from_object(env, state, box.PlaceholderForeground());
    } else {
      Brush brush = nullptr;
      if (!bare_win_ui__read_nullable(env, state, argv[1], "placeholderForeground", &brush)) return nullptr;

      box.PlaceholderForeground(brush);
    }
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

BARE_WIN_UI_PROPERTY(
  bare_win_ui_text_box_input_scope,
  TextBox,
  bare_win_ui__from_object(env, state, self.InputScope()),
  InputScope value = nullptr;
  if (!bare_win_ui__read_nullable(env, state, argv[1], "inputScope", &value)) return nullptr;

  self.InputScope(value);
)

static js_value_t *
bare_win_ui_text_box_text_alignment(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  TextBox text_box = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &text_box) < 0) return nullptr;

  js_value_t *result = nullptr;

  try {
    if (argc == 1) {
      result = bare_win_ui__from_int32(env, int32_t(text_box.TextAlignment()));
    } else {
      int32_t text_alignment;
      if (!bare_win_ui__read_int32(env, argv[1], "text_alignment", &text_alignment)) return nullptr;

      text_box.TextAlignment(TextAlignment(text_alignment));
    }
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}
