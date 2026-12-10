#pragma once

#include <assert.h>
#include <js.h>

#include "bridging.h"

BARE_WIN_UI_EVENTS(
  bare_win_ui_image_listen,
  Image,
  BARE_WIN_UI_EVENT(ImageOpened, "imageOpened")
  BARE_WIN_UI_EVENT(ImageFailed, "imageFailed")
)

static js_value_t *
bare_win_ui_image_init(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  js_value_t *result;

  try {
    result = bare_win_ui__from_object(env, state, Image());
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

static js_value_t *
bare_win_ui_image_source(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  Image image = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &image) < 0) return nullptr;

  js_value_t *result = nullptr;

  try {
    if (argc == 1) {
      result = bare_win_ui__from_object(env, state, image.Source());
    } else {
      ImageSource source = nullptr;
      if (!bare_win_ui__read_nullable(env, state, argv[1], "source", &source)) return nullptr;

      image.Source(source);
    }
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

static js_value_t *
bare_win_ui_image_stretch(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  Image image = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &image) < 0) return nullptr;

  js_value_t *result = nullptr;

  try {
    if (argc == 1) {
      err = js_create_int32(env, static_cast<int32_t>(image.Stretch()), &result);
      assert(err == 0);
    } else {
      int32_t stretch;
      if (!bare_win_ui__read_int32(env, argv[1], "stretch", &stretch)) return nullptr;

      image.Stretch(static_cast<Stretch>(stretch));
    }
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}
