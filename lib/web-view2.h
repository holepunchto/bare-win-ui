#pragma once

#include <assert.h>
#include <js.h>

#include "bridging.h"

BARE_WIN_UI_FUNCTION(
  bare_win_ui_web_view2_init,
  0,
  result = bare_win_ui__from_object(env, state, WebView2());
)

BARE_WIN_UI_GETTER(
  bare_win_ui_web_view2_core_web_view2,
  WebView2,
  bare_win_ui__from_object(env, state, self.CoreWebView2())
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

BARE_WIN_UI_METHOD(
  bare_win_ui_web_view2_navigate_to_string,
  WebView2,
  1,
  hstring html_content;
  if (!bare_win_ui__read_string(env, argv[1], "htmlContent", &html_content)) return nullptr;

  self.NavigateToString(html_content);
)

BARE_WIN_UI_METHOD(
  bare_win_ui_web_view2_reload,
  WebView2,
  0,
  self.Reload();
)

BARE_WIN_UI_METHOD(
  bare_win_ui_web_view2_go_back,
  WebView2,
  0,
  self.GoBack();
)

BARE_WIN_UI_METHOD(
  bare_win_ui_web_view2_go_forward,
  WebView2,
  0,
  self.GoForward();
)
