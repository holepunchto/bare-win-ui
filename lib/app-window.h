#pragma once

#include <assert.h>
#include <js.h>

#include "bridging.h"

// A `WindowId` only wraps the number the system knows a window by, so the
// number crosses.
static js_value_t *
bare_win_ui_app_window_id(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 1;
  js_value_t *argv[1];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1);

  AppWindow window = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &window) < 0) return nullptr;

  js_value_t *result;

  try {
    err = js_create_bigint_uint64(env, window.Id().Value, &result);
    assert(err == 0);
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

static js_value_t *
bare_win_ui_app_window_size(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 1;
  js_value_t *argv[1];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1);

  AppWindow window = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &window) < 0) return nullptr;

  js_value_t *result;

  try {
    auto size = window.Size();

    result = bare_win_ui__from_fields(env, {{"width", double(size.Width)}, {"height", double(size.Height)}});
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

static js_value_t *
bare_win_ui_app_window_position(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 1;
  js_value_t *argv[1];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1);

  AppWindow window = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &window) < 0) return nullptr;

  js_value_t *result;

  try {
    auto position = window.Position();

    result = bare_win_ui__from_fields(env, {{"x", double(position.X)}, {"y", double(position.Y)}});
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

static js_value_t *
bare_win_ui_app_window_is_visible(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 1;
  js_value_t *argv[1];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1);

  AppWindow window = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &window) < 0) return nullptr;

  js_value_t *result;

  try {
    err = js_get_boolean(env, window.IsVisible(), &result);
    assert(err == 0);
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

BARE_WIN_UI_METHOD(
  bare_win_ui_app_window_show,
  AppWindow,
  1,
  if (argc == 1) {
    self.Show();
  } else {
    bool activate_window;
    if (!bare_win_ui__read_bool(env, argv[1], "activateWindow", &activate_window)) return nullptr;

    self.Show(activate_window);
  }
)

static js_value_t *
bare_win_ui_app_window_hide(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 1;
  js_value_t *argv[1];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1);

  AppWindow window = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &window) < 0) return nullptr;

  try {
    window.Hide();
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);
  }

  return nullptr;
}

static bool
bare_win_ui_app_window__read_size(js_env_t *env, js_value_t **argv, SizeInt32 *result) {
  return bare_win_ui__read_int32(env, argv[1], "width", &result->Width) && bare_win_ui__read_int32(env, argv[2], "height", &result->Height);
}

BARE_WIN_UI_METHOD(
  bare_win_ui_app_window_resize,
  AppWindow,
  2,
  SizeInt32 size;
  if (!bare_win_ui_app_window__read_size(env, argv, &size)) return nullptr;

  self.Resize(size);
)

BARE_WIN_UI_METHOD(
  bare_win_ui_app_window_resize_client,
  AppWindow,
  2,
  SizeInt32 size;
  if (!bare_win_ui_app_window__read_size(env, argv, &size)) return nullptr;

  self.ResizeClient(size);
)

BARE_WIN_UI_GETTER(
  bare_win_ui_app_window_client_size,
  AppWindow,
  bare_win_ui__from_fields(env, {{"width", self.ClientSize().Width}, {"height", self.ClientSize().Height}})
)

BARE_WIN_UI_EVENTS(
  bare_win_ui_app_window_listen,
  AppWindow,
  BARE_WIN_UI_TOKEN_EVENT(Closing, "closing")
  BARE_WIN_UI_TOKEN_EVENT(Destroying, "destroying")
)
