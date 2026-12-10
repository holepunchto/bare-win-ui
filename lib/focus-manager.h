#pragma once

#include <assert.h>
#include <js.h>

#include "bridging.h"

BARE_WIN_UI_FUNCTION(
  bare_win_ui_focus_manager_try_move_focus,
  2,
  FocusNavigationDirection direction;
  if (!bare_win_ui__read_enum(env, argv[0], "focusNavigationDirection", &direction)) return nullptr;

  if (argc == 1) {
    result = bare_win_ui__from_boolean(env, FocusManager::TryMoveFocus(direction));
  } else {
    FindNextElementOptions options = nullptr;
    if (!bare_win_ui__read_object(env, state, argv[1], "focusNavigationOptions", &options)) return nullptr;

    result = bare_win_ui__from_boolean(env, FocusManager::TryMoveFocus(direction, options));
  }
)

BARE_WIN_UI_FUNCTION(
  bare_win_ui_find_next_element_options_init,
  0,
  result = bare_win_ui__from_object(env, state, FindNextElementOptions());
)

BARE_WIN_UI_PROPERTY(
  bare_win_ui_find_next_element_options_search_root,
  FindNextElementOptions,
  bare_win_ui__from_object(env, state, self.SearchRoot()),
  DependencyObject value = nullptr;
  if (!bare_win_ui__read_nullable(env, state, argv[1], "searchRoot", &value)) return nullptr;

  self.SearchRoot(value);
)
