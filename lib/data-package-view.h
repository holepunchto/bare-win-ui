#pragma once

#include <assert.h>
#include <js.h>

#include "bridging.h"

static js_value_t *
bare_win_ui_data_package_view_contains(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 2);

  DataPackageView view = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &view) < 0) return nullptr;

  hstring format;
  if (!bare_win_ui__read_string(env, argv[1], "format", &format)) return nullptr;

  js_value_t *result;

  try {
    result = bare_win_ui__from_boolean(env, view.Contains(format));
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

BARE_WIN_UI_METHOD(
  bare_win_ui_data_package_view_get_text_async,
  DataPackageView,
  0,
  result = bare_win_ui__promise(env, [&] { return self.GetTextAsync(); }, [env](hstring const &value) {
    return bare_win_ui__from_string(env, value);
  });
)

BARE_WIN_UI_GETTER(
  bare_win_ui_data_package_view_requested_operation,
  DataPackageView,
  bare_win_ui__from_double(env, double(self.RequestedOperation()))
)

BARE_WIN_UI_FUNCTION(
  bare_win_ui_standard_data_formats,
  0,
  err = js_create_object(env, &result);
  assert(err == 0);

  err = js_set_named_property(env, result, "text", bare_win_ui__from_string(env, StandardDataFormats::Text()));
  assert(err == 0);

  err = js_set_named_property(env, result, "uri", bare_win_ui__from_string(env, StandardDataFormats::Uri()));
  assert(err == 0);

  err = js_set_named_property(env, result, "html", bare_win_ui__from_string(env, StandardDataFormats::Html()));
  assert(err == 0);

  err = js_set_named_property(env, result, "rtf", bare_win_ui__from_string(env, StandardDataFormats::Rtf()));
  assert(err == 0);

  err = js_set_named_property(env, result, "bitmap", bare_win_ui__from_string(env, StandardDataFormats::Bitmap()));
  assert(err == 0);

  err = js_set_named_property(env, result, "storageItems", bare_win_ui__from_string(env, StandardDataFormats::StorageItems()));
  assert(err == 0);

  err = js_set_named_property(env, result, "webLink", bare_win_ui__from_string(env, StandardDataFormats::WebLink()));
  assert(err == 0);

  err = js_set_named_property(env, result, "applicationLink", bare_win_ui__from_string(env, StandardDataFormats::ApplicationLink()));
  assert(err == 0);

  err = js_set_named_property(env, result, "userActivityJsonArray", bare_win_ui__from_string(env, StandardDataFormats::UserActivityJsonArray()));
  assert(err == 0);
)
