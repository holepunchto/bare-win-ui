#pragma once

#include <assert.h>
#include <js.h>

#include "bridging.h"

BARE_WIN_UI_FUNCTION(
  bare_win_ui_bitmap_image_init,
  1,
  if (argc == 0) {
    result = bare_win_ui__from_object(env, state, BitmapImage());
  } else {
    Uri uri_source = nullptr;
    if (!bare_win_ui__read_uri(env, argv[0], "uriSource", &uri_source)) return nullptr;

    result = bare_win_ui__from_object(env, state, BitmapImage(uri_source));
  }
)

BARE_WIN_UI_EVENTS(
  bare_win_ui_bitmap_image_listen,
  BitmapImage,
  BARE_WIN_UI_EVENT(ImageOpened, "imageOpened")
  BARE_WIN_UI_EVENT(ImageFailed, "imageFailed")
)

BARE_WIN_UI_PROPERTY(
  bare_win_ui_bitmap_image_uri_source,
  BitmapImage,
  bare_win_ui__from_uri(env, self.UriSource()),
  Uri value = nullptr;
  if (!bare_win_ui__read_uri(env, argv[1], "uriSource", &value)) return nullptr;

  self.UriSource(value);
)

static js_value_t *
bare_win_ui_bitmap_source_pixel_width(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 1;
  js_value_t *argv[1];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1);

  BitmapSource source = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &source) < 0) return nullptr;

  js_value_t *result;

  try {
    err = js_create_int32(env, source.PixelWidth(), &result);
    assert(err == 0);
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

static js_value_t *
bare_win_ui_bitmap_source_pixel_height(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 1;
  js_value_t *argv[1];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1);

  BitmapSource source = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &source) < 0) return nullptr;

  js_value_t *result;

  try {
    err = js_create_int32(env, source.PixelHeight(), &result);
    assert(err == 0);
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}
