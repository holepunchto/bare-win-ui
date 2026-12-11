#pragma once

#include <assert.h>
#include <chrono>
#include <js.h>

#include "bridging.h"

BARE_WIN_UI_FUNCTION(
  bare_win_ui_routed_event_args_init,
  0,
  result = bare_win_ui__from_object(env, state, RoutedEventArgs());
)

BARE_WIN_UI_FUNCTION(
  bare_win_ui_scroll_viewer_view_changed_event_args_init,
  0,
  result = bare_win_ui__from_object(env, state, ScrollViewerViewChangedEventArgs());
)

BARE_WIN_UI_GETTER(
  bare_win_ui_routed_event_args_original_source,
  RoutedEventArgs,
  bare_win_ui__from_object(env, state, self.OriginalSource())
)

BARE_WIN_UI_GETTER(
  bare_win_ui_pointer_routed_event_args_pointer,
  PointerRoutedEventArgs,
  bare_win_ui__from_object(env, state, self.Pointer())
)

BARE_WIN_UI_PROPERTY(
  bare_win_ui_pointer_routed_event_args_handled,
  PointerRoutedEventArgs,
  bare_win_ui__from_boolean(env, self.Handled()),
  bool value;
  if (!bare_win_ui__read_bool(env, argv[1], "handled", &value)) return nullptr;

  self.Handled(value);
)

BARE_WIN_UI_METHOD(
  bare_win_ui_pointer_routed_event_args_get_current_point,
  PointerRoutedEventArgs,
  1,
  UIElement relative_to = nullptr;
  if (!bare_win_ui__read_nullable(env, state, argv[1], "relativeTo", &relative_to)) return nullptr;

  result = bare_win_ui__from_object(env, state, self.GetCurrentPoint(relative_to));
)

BARE_WIN_UI_GETTER(
  bare_win_ui_key_routed_event_args_key,
  KeyRoutedEventArgs,
  bare_win_ui__from_double(env, double(self.Key()))
)

BARE_WIN_UI_GETTER(
  bare_win_ui_key_routed_event_args_original_key,
  KeyRoutedEventArgs,
  bare_win_ui__from_double(env, double(self.OriginalKey()))
)

BARE_WIN_UI_PROPERTY(
  bare_win_ui_key_routed_event_args_handled,
  KeyRoutedEventArgs,
  bare_win_ui__from_boolean(env, self.Handled()),
  bool value;
  if (!bare_win_ui__read_bool(env, argv[1], "handled", &value)) return nullptr;

  self.Handled(value);
)

BARE_WIN_UI_GETTER(
  bare_win_ui_exception_routed_event_args_error_message,
  ExceptionRoutedEventArgs,
  bare_win_ui__from_string(env, self.ErrorMessage())
)

BARE_WIN_UI_GETTER(
  bare_win_ui_text_box_text_changing_event_args_is_content_changing,
  TextBoxTextChangingEventArgs,
  bare_win_ui__from_boolean(env, self.IsContentChanging())
)

BARE_WIN_UI_GETTER(
  bare_win_ui_scroll_viewer_view_changed_event_args_is_intermediate,
  ScrollViewerViewChangedEventArgs,
  bare_win_ui__from_boolean(env, self.IsIntermediate())
)

BARE_WIN_UI_GETTER(
  bare_win_ui_window_size_changed_event_args_size,
  WindowSizeChangedEventArgs,
  bare_win_ui__from_size(env, self.Size())
)

BARE_WIN_UI_PROPERTY(
  bare_win_ui_window_size_changed_event_args_handled,
  WindowSizeChangedEventArgs,
  bare_win_ui__from_boolean(env, self.Handled()),
  bool value;
  if (!bare_win_ui__read_bool(env, argv[1], "handled", &value)) return nullptr;

  self.Handled(value);
)

BARE_WIN_UI_PROPERTY(
  bare_win_ui_app_window_closing_event_args_cancel,
  AppWindowClosingEventArgs,
  bare_win_ui__from_boolean(env, self.Cancel()),
  bool value;
  if (!bare_win_ui__read_bool(env, argv[1], "cancel", &value)) return nullptr;

  self.Cancel(value);
)

// A `TimeSpan` is a number of milliseconds.
BARE_WIN_UI_GETTER(
  bare_win_ui_rendering_event_args_rendering_time,
  RenderingEventArgs,
  bare_win_ui__from_double(env, std::chrono::duration<double, std::milli>(self.RenderingTime()).count())
)

BARE_WIN_UI_GETTER(
  bare_win_ui_pointer_pointer_id,
  Pointer,
  bare_win_ui__from_uint32(env, self.PointerId())
)

BARE_WIN_UI_GETTER(
  bare_win_ui_pointer_pointer_device_type,
  Pointer,
  bare_win_ui__from_double(env, double(self.PointerDeviceType()))
)

BARE_WIN_UI_GETTER(
  bare_win_ui_pointer_is_in_contact,
  Pointer,
  bare_win_ui__from_boolean(env, self.IsInContact())
)

BARE_WIN_UI_GETTER(
  bare_win_ui_pointer_is_in_range,
  Pointer,
  bare_win_ui__from_boolean(env, self.IsInRange())
)

BARE_WIN_UI_GETTER(
  bare_win_ui_pointer_point_position,
  PointerPoint,
  bare_win_ui__from_point(env, self.Position().X, self.Position().Y)
)

BARE_WIN_UI_GETTER(
  bare_win_ui_pointer_point_pointer_id,
  PointerPoint,
  bare_win_ui__from_uint32(env, self.PointerId())
)

BARE_WIN_UI_GETTER(
  bare_win_ui_pointer_point_pointer_device_type,
  PointerPoint,
  bare_win_ui__from_double(env, double(self.PointerDeviceType()))
)

BARE_WIN_UI_GETTER(
  bare_win_ui_pointer_point_is_in_contact,
  PointerPoint,
  bare_win_ui__from_boolean(env, self.IsInContact())
)

BARE_WIN_UI_GETTER(
  bare_win_ui_pointer_point_frame_id,
  PointerPoint,
  bare_win_ui__from_uint32(env, self.FrameId())
)

BARE_WIN_UI_GETTER(
  bare_win_ui_pointer_point_timestamp,
  PointerPoint,
  bare_win_ui__from_double(env, double(self.Timestamp()))
)
