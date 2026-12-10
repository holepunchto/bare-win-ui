#pragma once

#include <assert.h>
#include <js.h>

#include "bridging.h"

BARE_WIN_UI_EVENTS(
  bare_win_ui_toggle_switch_listen,
  ToggleSwitch,
  BARE_WIN_UI_EVENT(Toggled, "toggled")
)

static js_value_t *
bare_win_ui_toggle_switch_init(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  js_value_t *result;

  try {
    result = bare_win_ui__from_object(env, state, ToggleSwitch());
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

static js_value_t *
bare_win_ui_toggle_switch_is_on(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  ToggleSwitch control = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &control) < 0) return nullptr;

  js_value_t *result = nullptr;

  try {
    if (argc == 1) {
      result = bare_win_ui__from_boolean(env, control.IsOn());
    } else {
      bool value;
      if (!bare_win_ui__read_bool(env, argv[1], "isOn", &value)) return nullptr;

      control.IsOn(value);
    }
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

BARE_WIN_UI_PROPERTY(
  bare_win_ui_toggle_switch_on_content,
  ToggleSwitch,
  bare_win_ui__from_inspectable(env, state, self.OnContent()),
  IInspectable value;
  if (!bare_win_ui__read_inspectable(env, state, argv[1], "onContent", &value)) return nullptr;

  self.OnContent(value);
)

BARE_WIN_UI_PROPERTY(
  bare_win_ui_toggle_switch_off_content,
  ToggleSwitch,
  bare_win_ui__from_inspectable(env, state, self.OffContent()),
  IInspectable value;
  if (!bare_win_ui__read_inspectable(env, state, argv[1], "offContent", &value)) return nullptr;

  self.OffContent(value);
)
