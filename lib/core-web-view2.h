#pragma once

#include <assert.h>
#include <js.h>

#include "bridging.h"

BARE_WIN_UI_GETTER(
  bare_win_ui_core_web_view2_settings,
  CoreWebView2,
  bare_win_ui__from_object(env, state, self.Settings())
)

BARE_WIN_UI_METHOD(
  bare_win_ui_core_web_view2_navigate,
  CoreWebView2,
  1,
  hstring uri;
  if (!bare_win_ui__read_string(env, argv[1], "uri", &uri)) return nullptr;

  self.Navigate(uri);
)

BARE_WIN_UI_METHOD(
  bare_win_ui_core_web_view2_navigate_to_string,
  CoreWebView2,
  1,
  hstring html_content;
  if (!bare_win_ui__read_string(env, argv[1], "htmlContent", &html_content)) return nullptr;

  self.NavigateToString(html_content);
)

BARE_WIN_UI_METHOD(
  bare_win_ui_core_web_view2_open_dev_tools_window,
  CoreWebView2,
  0,
  self.OpenDevToolsWindow();
)
