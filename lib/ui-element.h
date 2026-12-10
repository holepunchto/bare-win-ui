#pragma once

#include <assert.h>
#include <js.h>

#include "bridging.h"

BARE_WIN_UI_PROPERTY(
  bare_win_ui_ui_element_opacity,
  UIElement,
  bare_win_ui__from_double(env, self.Opacity()),
  double value;
  if (!bare_win_ui__read_double(env, argv[1], "opacity", &value)) return nullptr;

  self.Opacity(value);
)

BARE_WIN_UI_TYPED_SETTER(
  bare_win_ui_ui_element_opacity_typed,
  UIElement,
  self.Opacity(value);
)

BARE_WIN_UI_EVENTS(
  bare_win_ui_ui_element_listen,
  UIElement,
  BARE_WIN_UI_EVENT(PointerPressed, "pointerPressed")
  BARE_WIN_UI_EVENT(PointerReleased, "pointerReleased")
  BARE_WIN_UI_EVENT(PointerMoved, "pointerMoved")
  BARE_WIN_UI_EVENT(PointerCanceled, "pointerCanceled")
  BARE_WIN_UI_EVENT(GotFocus, "gotFocus")
  BARE_WIN_UI_EVENT(LostFocus, "lostFocus")
  BARE_WIN_UI_EVENT(KeyDown, "keyDown")
)

BARE_WIN_UI_METHOD(
  bare_win_ui_ui_element_measure,
  UIElement,
  2,
  double width, height;

  if (!bare_win_ui__read_double(env, argv[1], "width", &width)) return nullptr;
  if (!bare_win_ui__read_double(env, argv[2], "height", &height)) return nullptr;

  self.Measure(Size(static_cast<float>(width), static_cast<float>(height)));
)

BARE_WIN_UI_METHOD(
  bare_win_ui_ui_element_update_layout,
  UIElement,
  0,
  self.UpdateLayout();
)

BARE_WIN_UI_GETTER(
  bare_win_ui_ui_element_desired_size,
  UIElement,
  bare_win_ui__from_size(env, self.DesiredSize())
)

// Declared protected, but WinRT does not enforce that at the ABI, so the
// cursor can be set from outside the class without a subclass.
BARE_WIN_UI_PROPERTY(
  bare_win_ui_ui_element_protected_cursor,
  UIElement,
  bare_win_ui__from_object(env, state, self.as<IUIElementProtected>().ProtectedCursor()),
  InputCursor cursor = nullptr;
  if (!bare_win_ui__read_nullable(env, state, argv[1], "value", &cursor)) return nullptr;

  self.as<IUIElementProtected>().ProtectedCursor(cursor);
)

BARE_WIN_UI_METHOD(
  bare_win_ui_ui_element_transform_to_visual,
  UIElement,
  1,
  UIElement visual = nullptr;
  if (!bare_win_ui__read_nullable(env, state, argv[1], "visual", &visual)) return nullptr;

  result = bare_win_ui__from_object(env, state, self.TransformToVisual(visual));
)

BARE_WIN_UI_PROPERTY(
  bare_win_ui_ui_element_xaml_root,
  UIElement,
  bare_win_ui__from_object(env, state, self.XamlRoot()),
  XamlRoot root = nullptr;
  if (!bare_win_ui__read_nullable(env, state, argv[1], "value", &root)) return nullptr;

  self.XamlRoot(root);
)

BARE_WIN_UI_METHOD(
  bare_win_ui_ui_element_capture_pointer,
  UIElement,
  1,
  Pointer pointer = nullptr;
  if (!bare_win_ui__read_nullable(env, state, argv[1], "value", &pointer)) return nullptr;

  result = bare_win_ui__from_boolean(env, self.CapturePointer(pointer));
)

BARE_WIN_UI_METHOD(
  bare_win_ui_ui_element_release_pointer_captures,
  UIElement,
  0,
  self.ReleasePointerCaptures();
)

BARE_WIN_UI_PROPERTY(
  bare_win_ui_ui_element_is_hit_test_visible,
  UIElement,
  bare_win_ui__from_boolean(env, self.IsHitTestVisible()),
  bool value;
  if (!bare_win_ui__read_bool(env, argv[1], "isHitTestVisible", &value)) return nullptr;

  self.IsHitTestVisible(value);
)

BARE_WIN_UI_PROPERTY(
  bare_win_ui_ui_element_transform_matrix,
  UIElement,
  bare_win_ui__from_matrix(env, self.TransformMatrix()),
  Numerics::float4x4 matrix;
  if (!bare_win_ui__read_matrix(env, argv[1], "transformMatrix", &matrix)) return nullptr;

  self.TransformMatrix(matrix);
)

BARE_WIN_UI_METHOD(
  bare_win_ui_ui_element_focus,
  UIElement,
  1,
  FocusState value;
  if (!bare_win_ui__read_enum(env, argv[1], "value", &value)) return nullptr;

  result = bare_win_ui__from_boolean(env, self.Focus(value));
)

BARE_WIN_UI_PROPERTY(
  bare_win_ui_ui_element_use_system_focus_visuals,
  UIElement,
  bare_win_ui__from_boolean(env, self.UseSystemFocusVisuals()),
  bool value;
  if (!bare_win_ui__read_bool(env, argv[1], "useSystemFocusVisuals", &value)) return nullptr;

  self.UseSystemFocusVisuals(value);
)
