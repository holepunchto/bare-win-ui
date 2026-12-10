#pragma once

#include <assert.h>
#include <js.h>

#include "bridging.h"

static js_value_t *
bare_win_ui_composition_sprite_shape_geometry(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  CompositionSpriteShape shape = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &shape) < 0) return nullptr;

  js_value_t *result = nullptr;

  try {
    if (argc == 1) {
      result = bare_win_ui__from_object(env, state, shape.Geometry());
    } else {
      CompositionGeometry geometry = nullptr;
      if (!bare_win_ui__read_nullable(env, state, argv[1], "geometry", &geometry)) return nullptr;

      shape.Geometry(geometry);
    }
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

static js_value_t *
bare_win_ui_composition_sprite_shape_fill_brush(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  CompositionSpriteShape shape = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &shape) < 0) return nullptr;

  js_value_t *result = nullptr;

  try {
    if (argc == 1) {
      result = bare_win_ui__from_object(env, state, shape.FillBrush());
    } else {
      CompositionBrush fill_brush = nullptr;
      if (!bare_win_ui__read_nullable(env, state, argv[1], "fill_brush", &fill_brush)) return nullptr;

      shape.FillBrush(fill_brush);
    }
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

static js_value_t *
bare_win_ui_composition_sprite_shape_stroke_brush(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  CompositionSpriteShape shape = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &shape) < 0) return nullptr;

  js_value_t *result = nullptr;

  try {
    if (argc == 1) {
      result = bare_win_ui__from_object(env, state, shape.StrokeBrush());
    } else {
      CompositionBrush stroke_brush = nullptr;
      if (!bare_win_ui__read_nullable(env, state, argv[1], "stroke_brush", &stroke_brush)) return nullptr;

      shape.StrokeBrush(stroke_brush);
    }
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

static js_value_t *
bare_win_ui_composition_sprite_shape_stroke_thickness(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  CompositionSpriteShape shape = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &shape) < 0) return nullptr;

  js_value_t *result = nullptr;

  try {
    if (argc == 1) {
      result = bare_win_ui__from_double(env, shape.StrokeThickness());
    } else {
      float stroke_thickness;
      if (!bare_win_ui__read_float(env, argv[1], "stroke_thickness", &stroke_thickness)) return nullptr;

      shape.StrokeThickness(stroke_thickness);
    }
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

BARE_WIN_UI_GETTER(
  bare_win_ui_composition_sprite_shape_stroke_dash_array,
  CompositionSpriteShape,
  bare_win_ui__from_object(env, state, self.StrokeDashArray())
)

BARE_WIN_UI_GETTER(
  bare_win_ui_composition_stroke_dash_array_size,
  CompositionStrokeDashArray,
  bare_win_ui__from_uint32(env, self.Size())
)

BARE_WIN_UI_METHOD(
  bare_win_ui_composition_stroke_dash_array_get_at,
  CompositionStrokeDashArray,
  1,
  uint32_t index;
  if (!bare_win_ui__read_uint32(env, argv[1], "index", &index)) return nullptr;

  result = bare_win_ui__from_double(env, self.GetAt(index));
)

BARE_WIN_UI_METHOD(
  bare_win_ui_composition_stroke_dash_array_index_of,
  CompositionStrokeDashArray,
  1,
  float value;
  if (!bare_win_ui__read_float(env, argv[1], "value", &value)) return nullptr;

  uint32_t index;

  if (self.IndexOf(value, index)) result = bare_win_ui__from_uint32(env, index);
  else result = bare_win_ui__from_null(env);
)

BARE_WIN_UI_METHOD(
  bare_win_ui_composition_stroke_dash_array_set_at,
  CompositionStrokeDashArray,
  2,
  uint32_t index;
  if (!bare_win_ui__read_uint32(env, argv[1], "index", &index)) return nullptr;

  float value;
  if (!bare_win_ui__read_float(env, argv[2], "value", &value)) return nullptr;

  self.SetAt(index, value);
)

BARE_WIN_UI_METHOD(
  bare_win_ui_composition_stroke_dash_array_insert_at,
  CompositionStrokeDashArray,
  2,
  uint32_t index;
  if (!bare_win_ui__read_uint32(env, argv[1], "index", &index)) return nullptr;

  float value;
  if (!bare_win_ui__read_float(env, argv[2], "value", &value)) return nullptr;

  self.InsertAt(index, value);
)

BARE_WIN_UI_METHOD(
  bare_win_ui_composition_stroke_dash_array_remove_at,
  CompositionStrokeDashArray,
  1,
  uint32_t index;
  if (!bare_win_ui__read_uint32(env, argv[1], "index", &index)) return nullptr;

  self.RemoveAt(index);
)

BARE_WIN_UI_METHOD(
  bare_win_ui_composition_stroke_dash_array_append,
  CompositionStrokeDashArray,
  1,
  float value;
  if (!bare_win_ui__read_float(env, argv[1], "value", &value)) return nullptr;

  self.Append(value);
)

BARE_WIN_UI_METHOD(
  bare_win_ui_composition_stroke_dash_array_remove_at_end,
  CompositionStrokeDashArray,
  0,
  self.RemoveAtEnd();
)

BARE_WIN_UI_METHOD(
  bare_win_ui_composition_stroke_dash_array_clear,
  CompositionStrokeDashArray,
  0,
  self.Clear();
)
