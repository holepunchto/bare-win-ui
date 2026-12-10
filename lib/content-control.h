#pragma once

#include <assert.h>
#include <js.h>

#include "bridging.h"

BARE_WIN_UI_FUNCTION(
  bare_win_ui_content_control_init,
  0,
  result = bare_win_ui__from_object(env, state, ContentControl());
)

BARE_WIN_UI_PROPERTY(
  bare_win_ui_content_control_content,
  ContentControl,
  bare_win_ui__from_inspectable(env, state, self.Content()),
  IInspectable value;
  if (!bare_win_ui__read_inspectable(env, state, argv[1], "content", &value)) return nullptr;

  self.Content(value);
)
