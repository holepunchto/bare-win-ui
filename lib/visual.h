#pragma once

#include <assert.h>
#include <js.h>

#include "bridging.h"

static js_value_t *
bare_win_ui_visual_size(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 3;
  js_value_t *argv[3];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1 || argc == 3);

  Visual visual = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &visual) < 0) return nullptr;

  js_value_t *result = nullptr;

  try {
    if (argc == 1) {
      result = bare_win_ui__from_float2(env, visual.Size());
    } else {
      float x;
      if (!bare_win_ui__read_float(env, argv[1], "x", &x)) return nullptr;

      float y;
      if (!bare_win_ui__read_float(env, argv[2], "y", &y)) return nullptr;

      visual.Size({x, y});
    }
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

static void
bare_win_ui_visual_size_typed(js_value_t *receiver, uint32_t bare_tag, double x, double y, js_typed_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_typed_callback_info(info, NULL, (void **) &state);
  assert(err == 0);

  Visual visual = nullptr;
  if (!bare_win_ui__read_typed(info, state, bare_tag, &visual)) return;

  try {
    visual.Size({float(x), float(y)});
  } catch (hresult_error const &error) {
    bare_win_ui__throw_typed_error(info, error);
  }
}

static js_value_t *
bare_win_ui_visual_clip(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  Visual visual = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &visual) < 0) return nullptr;

  js_value_t *result = nullptr;

  try {
    if (argc == 1) {
      result = bare_win_ui__from_object(env, state, visual.Clip());
    } else {
      CompositionClip clip = nullptr;
      if (!bare_win_ui__read_nullable(env, state, argv[1], "clip", &clip)) return nullptr;

      visual.Clip(clip);
    }
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

BARE_WIN_UI_PROPERTY(
  bare_win_ui_visual_transform_matrix,
  Visual,
  bare_win_ui__from_matrix(env, self.TransformMatrix()),
  Numerics::float4x4 value;
  if (!bare_win_ui__read_matrix(env, argv[1], "transformMatrix", &value)) return nullptr;

  self.TransformMatrix(value);
)
