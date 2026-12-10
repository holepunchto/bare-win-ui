#pragma once

#include <assert.h>
#include <js.h>

#include "bridging.h"

static js_value_t *
bare_win_ui_win32_interop_get_window_from_window_id(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1);

  uint64_t id;
  if (!bare_win_ui__read_bigint(env, argv[0], "id", &id)) return nullptr;

  HWND window;

  try {
    window = GetWindowFromWindowId(WindowId{id});
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  js_value_t *result;
  err = js_create_bigint_uint64(env, uint64_t(uintptr_t(window)), &result);
  assert(err == 0);

  return result;
}

static js_value_t *
bare_win_ui_win32_interop_get_window_id_from_window(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1);

  uint64_t window;
  if (!bare_win_ui__read_bigint(env, argv[0], "window", &window)) return nullptr;

  WindowId id;

  try {
    id = GetWindowIdFromWindow(HWND(uintptr_t(window)));
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  js_value_t *result;
  err = js_create_bigint_uint64(env, id.Value, &result);
  assert(err == 0);

  return result;
}
