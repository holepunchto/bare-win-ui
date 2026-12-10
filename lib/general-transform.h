#pragma once

#include <assert.h>
#include <js.h>

#include "bridging.h"

BARE_WIN_UI_METHOD(
  bare_win_ui_general_transform_transform_point,
  GeneralTransform,
  2,
  Point point;
  if (!bare_win_ui__read_float(env, argv[1], "x", &point.X)) return nullptr;
  if (!bare_win_ui__read_float(env, argv[2], "y", &point.Y)) return nullptr;

  auto value = self.TransformPoint(point);

  result = bare_win_ui__from_point(env, value.X, value.Y);
)

BARE_WIN_UI_METHOD(
  bare_win_ui_general_transform_transform_bounds,
  GeneralTransform,
  4,
  Rect rect;
  if (!bare_win_ui__read_float(env, argv[1], "x", &rect.X)) return nullptr;
  if (!bare_win_ui__read_float(env, argv[2], "y", &rect.Y)) return nullptr;
  if (!bare_win_ui__read_float(env, argv[3], "width", &rect.Width)) return nullptr;
  if (!bare_win_ui__read_float(env, argv[4], "height", &rect.Height)) return nullptr;

  result = bare_win_ui__from_rect(env, self.TransformBounds(rect));
)

BARE_WIN_UI_GETTER(
  bare_win_ui_general_transform_inverse,
  GeneralTransform,
  bare_win_ui__from_object(env, state, self.Inverse())
)
