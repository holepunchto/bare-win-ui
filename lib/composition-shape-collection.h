#pragma once

#include <assert.h>
#include <js.h>

#include "bridging.h"

static js_value_t *
bare_win_ui_composition_shape_collection_size(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 1;
  js_value_t *argv[1];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1);

  CompositionShapeCollection collection = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &collection) < 0) return nullptr;

  js_value_t *result = nullptr;

  try {
    result = bare_win_ui__from_double(env, collection.Size());
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

static js_value_t *
bare_win_ui_composition_shape_collection_get_at(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 2);

  CompositionShapeCollection collection = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &collection) < 0) return nullptr;

  js_value_t *result = nullptr;

  try {
    uint32_t index;
    if (!bare_win_ui__read_uint32(env, argv[1], "index", &index)) return nullptr;

    result = bare_win_ui__from_object(env, state, collection.GetAt(index));
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

static js_value_t *
bare_win_ui_composition_shape_collection_index_of(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 2);

  CompositionShapeCollection collection = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &collection) < 0) return nullptr;

  js_value_t *result = nullptr;

  try {
    CompositionShape value = nullptr;
    if (bare_winrt_read_type(env, state->registry, argv[1], "value", &value) < 0) return nullptr;

    uint32_t index;

    if (collection.IndexOf(value, index)) result = bare_win_ui__from_uint32(env, index);
    else result = bare_win_ui__from_null(env);
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

static js_value_t *
bare_win_ui_composition_shape_collection_append(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 2);

  CompositionShapeCollection collection = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &collection) < 0) return nullptr;

  js_value_t *result = nullptr;

  try {
    CompositionShape value = nullptr;
    if (bare_winrt_read_type(env, state->registry, argv[1], "value", &value) < 0) return nullptr;

    collection.Append(value);
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

static js_value_t *
bare_win_ui_composition_shape_collection_insert_at(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 3;
  js_value_t *argv[3];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 3);

  CompositionShapeCollection collection = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &collection) < 0) return nullptr;

  js_value_t *result = nullptr;

  try {
    uint32_t index;
    if (!bare_win_ui__read_uint32(env, argv[1], "index", &index)) return nullptr;

    CompositionShape value = nullptr;
    if (bare_winrt_read_type(env, state->registry, argv[2], "value", &value) < 0) return nullptr;

    collection.InsertAt(index, value);
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

static js_value_t *
bare_win_ui_composition_shape_collection_remove_at(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 2);

  CompositionShapeCollection collection = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &collection) < 0) return nullptr;

  js_value_t *result = nullptr;

  try {
    uint32_t index;
    if (!bare_win_ui__read_uint32(env, argv[1], "index", &index)) return nullptr;

    collection.RemoveAt(index);
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

static js_value_t *
bare_win_ui_composition_shape_collection_clear(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 1;
  js_value_t *argv[1];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1);

  CompositionShapeCollection collection = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &collection) < 0) return nullptr;

  js_value_t *result = nullptr;

  try {
    collection.Clear();
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}
