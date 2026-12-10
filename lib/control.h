#pragma once

#include <assert.h>
#include <js.h>

#include "bridging.h"

#define BARE_WIN_UI_CONTROL(name, get, set) \
  static js_value_t * \
  bare_win_ui_control_##name(js_env_t *env, js_callback_info_t *info) { \
    int err; \
\
    size_t argc = 2; \
    js_value_t *argv[2]; \
\
    bare_win_ui_state_t *state; \
    err = js_get_callback_info(env, info, &argc, argv, nullptr, (void **) &state); \
    assert(err == 0); \
\
    assert(argc == 1 || argc == 2); \
\
    Control control = nullptr; \
    if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &control) < 0) return nullptr; \
\
    js_value_t *result = nullptr; \
\
    try { \
      if (argc == 1) { \
        result = get; \
      } else { \
        set \
      } \
    } catch (hresult_error const &error) { \
      bare_win_ui__throw(env, error); \
\
      return nullptr; \
    } \
\
    return result; \
  }

BARE_WIN_UI_CONTROL(
  is_enabled,
  bare_win_ui__from_boolean(env, control.IsEnabled()),
  bool value;
  if (!bare_win_ui__read_bool(env, argv[1], "isEnabled", &value)) return nullptr;

  control.IsEnabled(value);
)

// A background is a property of `Panel` on a canvas and of `Control` on a text
// box, which are different classes, so both are bound.
BARE_WIN_UI_CONTROL(
  background,
  bare_win_ui__from_object(env, state, control.Background()),
  Brush brush = nullptr;
  if (!bare_win_ui__read_nullable(env, state, argv[1], "background", &brush)) return nullptr;

  control.Background(brush);
)
#undef BARE_WIN_UI_CONTROL

// A `Control` has its own background, border and corner radius, where a
// `Canvas` needs composition visuals. A composition visual on a templated
// control would fight its template.
static js_value_t *
bare_win_ui_control_border_brush(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  Control control = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &control) < 0) return nullptr;

  js_value_t *result = nullptr;

  try {
    if (argc == 1) {
      result = bare_win_ui__from_object(env, state, control.BorderBrush());
    } else {
      Brush brush = nullptr;
      if (!bare_win_ui__read_nullable(env, state, argv[1], "borderBrush", &brush)) return nullptr;

      control.BorderBrush(brush);
    }
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

static js_value_t *
bare_win_ui_control_foreground(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  Control control = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &control) < 0) return nullptr;

  js_value_t *result = nullptr;

  try {
    if (argc == 1) {
      result = bare_win_ui__from_object(env, state, control.Foreground());
    } else {
      Brush brush = nullptr;
      if (!bare_win_ui__read_nullable(env, state, argv[1], "foreground", &brush)) return nullptr;

      control.Foreground(brush);
    }
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

BARE_WIN_UI_PROPERTY(
  bare_win_ui_control_border_thickness,
  Control,
  bare_win_ui__from_thickness(env, self.BorderThickness()),
  Thickness value;
  if (!bare_win_ui__read_thickness(env, argv[1], "borderThickness", &value)) return nullptr;

  self.BorderThickness(value);
)

// The accessor for a named template part is protected, but at the ABI it is a
// public interface, which is the only way in from outside the control.
BARE_WIN_UI_METHOD(
  bare_win_ui_control_get_template_child,
  Control,
  1,
  hstring name;
  if (!bare_win_ui__read_string(env, argv[1], "childName", &name)) return nullptr;

  result = bare_win_ui__from_object(env, state, self.as<IControlProtected>().GetTemplateChild(name));
)

BARE_WIN_UI_PROPERTY(
  bare_win_ui_control_padding,
  Control,
  bare_win_ui__from_thickness(env, self.Padding()),
  Thickness value;
  if (!bare_win_ui__read_thickness(env, argv[1], "padding", &value)) return nullptr;

  self.Padding(value);
)

BARE_WIN_UI_PROPERTY(
  bare_win_ui_control_corner_radius,
  Control,
  bare_win_ui__from_corner_radius(env, self.CornerRadius()),
  CornerRadius value;
  if (!bare_win_ui__read_corner_radius(env, argv[1], "cornerRadius", &value)) return nullptr;

  self.CornerRadius(value);
)

static js_value_t *
bare_win_ui_control_vertical_content_alignment(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  Control control = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &control) < 0) return nullptr;

  js_value_t *result = nullptr;

  try {
    if (argc == 1) {
      err = js_create_int32(env, int32_t(control.VerticalContentAlignment()), &result);
      assert(err == 0);
    } else {
      int32_t alignment;
      if (!bare_win_ui__read_int32(env, argv[1], "alignment", &alignment)) return nullptr;

      control.VerticalContentAlignment(VerticalAlignment(alignment));
    }
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

static js_value_t *
bare_win_ui_control_horizontal_content_alignment(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  Control control = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &control) < 0) return nullptr;

  js_value_t *result = nullptr;

  try {
    if (argc == 1) {
      err = js_create_int32(env, int32_t(control.HorizontalContentAlignment()), &result);
      assert(err == 0);
    } else {
      int32_t alignment;
      if (!bare_win_ui__read_int32(env, argv[1], "alignment", &alignment)) return nullptr;

      control.HorizontalContentAlignment(HorizontalAlignment(alignment));
    }
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}
