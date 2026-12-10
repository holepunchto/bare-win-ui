#pragma once

#include <assert.h>
#include <js.h>

#include "bridging.h"

BARE_WIN_UI_FUNCTION(
  bare_win_ui_content_dialog_init,
  0,
  result = bare_win_ui__from_object(env, state, ContentDialog());
)

#define V(name, property) \
  static js_value_t * \
  name(js_env_t *env, js_callback_info_t *info) { \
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
    ContentDialog dialog = nullptr; \
    if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &dialog) < 0) return nullptr; \
\
    js_value_t *result = nullptr; \
\
    try { \
      if (argc == 1) { \
        result = bare_win_ui__from_string(env, dialog.property()); \
      } else { \
        hstring text; \
        if (!bare_win_ui__read_string(env, argv[1], "text", &text)) return nullptr; \
\
        dialog.property(text); \
      } \
    } catch (hresult_error const &error) { \
      bare_win_ui__throw(env, error); \
\
      return nullptr; \
    } \
\
    return result; \
  }

V(bare_win_ui_content_dialog_primary_button_text, PrimaryButtonText)
V(bare_win_ui_content_dialog_secondary_button_text, SecondaryButtonText)
V(bare_win_ui_content_dialog_close_button_text, CloseButtonText)
#undef V

BARE_WIN_UI_PROPERTY(
  bare_win_ui_content_dialog_title,
  ContentDialog,
  bare_win_ui__from_inspectable(env, state, self.Title()),
  IInspectable value;
  if (!bare_win_ui__read_inspectable(env, state, argv[1], "title", &value)) return nullptr;

  self.Title(value);
)

BARE_WIN_UI_PROPERTY(
  bare_win_ui_content_dialog_default_button,
  ContentDialog,
  bare_win_ui__from_double(env, double(self.DefaultButton())),
  ContentDialogButton value;
  if (!bare_win_ui__read_enum(env, argv[1], "defaultButton", &value)) return nullptr;

  self.DefaultButton(value);
)

BARE_WIN_UI_METHOD(
  bare_win_ui_content_dialog_show_async,
  ContentDialog,
  0,
  result = bare_win_ui__promise(env, [&] { return self.ShowAsync(); }, [env](ContentDialogResult value) {
    return bare_win_ui__from_double(env, double(value));
  });
)

BARE_WIN_UI_METHOD(
  bare_win_ui_content_dialog_hide,
  ContentDialog,
  0,
  self.Hide();
)
