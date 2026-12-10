#pragma once

#include <assert.h>
#include <js.h>

#include "bridging.h"

BARE_WIN_UI_FUNCTION(
  bare_win_ui_web_view2_init,
  0,
  result = bare_win_ui__from_object(env, state, WebView2());
)

BARE_WIN_UI_METHOD(
  bare_win_ui_web_view2_ensure_core_web_view2_async,
  WebView2,
  0,
  result = bare_win_ui__promise(env, [&] { return self.EnsureCoreWebView2Async(); }, nullptr);
)

BARE_WIN_UI_PROPERTY(
  bare_win_ui_web_view2_source,
  WebView2,
  bare_win_ui__from_uri(env, self.Source()),
  Uri value = nullptr;
  if (!bare_win_ui__read_uri(env, argv[1], "source", &value)) return nullptr;

  self.Source(value);
)

static bool
bare_win_ui_web_view2__core(js_env_t *env, bare_win_ui_state_t *state, js_value_t *value, CoreWebView2 *result) {
  int err;

  WebView2 web_view = nullptr;
  if (bare_winrt_read_type(env, state->registry, value, "handle", &web_view) < 0) return false;

  *result = web_view.CoreWebView2();

  if (*result == nullptr) {
    err = js_throw_error(env, nullptr, "The web view is not ready");
    assert(err == 0);

    return false;
  }

  return true;
}

static js_value_t *
bare_win_ui_web_view2_navigate(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 2);

  hstring uri;
  if (!bare_win_ui__read_string(env, argv[1], "uri", &uri)) return nullptr;

  try {
    CoreWebView2 core = nullptr;
    if (!bare_win_ui_web_view2__core(env, state, argv[0], &core)) return nullptr;

    core.Navigate(uri);
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);
  }

  return nullptr;
}

static js_value_t *
bare_win_ui_web_view2_navigate_to_string(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 2);

  hstring html_content;
  if (!bare_win_ui__read_string(env, argv[1], "htmlContent", &html_content)) return nullptr;

  try {
    CoreWebView2 core = nullptr;
    if (!bare_win_ui_web_view2__core(env, state, argv[0], &core)) return nullptr;

    core.NavigateToString(html_content);
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);
  }

  return nullptr;
}

static js_value_t *
bare_win_ui_web_view2_settings(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 1;
  js_value_t *argv[1];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1);

  WebView2 web_view = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &web_view) < 0) return nullptr;

  js_value_t *result = nullptr;

  try {
    auto core = web_view.CoreWebView2();

    result = bare_win_ui__from_object(env, state, core == nullptr ? nullptr : core.Settings());
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

static js_value_t *
bare_win_ui_web_view2_open_dev_tools_window(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 1;
  js_value_t *argv[1];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1);

  try {
    CoreWebView2 core = nullptr;
    if (!bare_win_ui_web_view2__core(env, state, argv[0], &core)) return nullptr;

    core.OpenDevToolsWindow();
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);
  }

  return nullptr;
}
