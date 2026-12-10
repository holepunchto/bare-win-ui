#pragma once

#include <assert.h>
#include <js.h>

#include "bridging.h"

static js_value_t *
bare_win_ui_framework_element_width(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  FrameworkElement element = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &element) < 0) return nullptr;

  js_value_t *result = nullptr;

  try {
    if (argc == 1) {
      result = bare_win_ui__from_double(env, element.Width());
    } else {
      double width;
      if (!bare_win_ui__read_double(env, argv[1], "width", &width)) return nullptr;

      element.Width(width);
    }
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

static void
bare_win_ui_framework_element_width_typed(js_value_t *receiver, uint32_t bare_tag, double value, js_typed_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_typed_callback_info(info, NULL, (void **) &state);
  assert(err == 0);

  FrameworkElement element = nullptr;
  if (!bare_win_ui__read_typed(info, state, bare_tag, &element)) return;

  try {
    element.Width(value);
  } catch (hresult_error const &error) {
    bare_win_ui__throw_typed_error(info, error);
  }
}

static js_value_t *
bare_win_ui_framework_element_height(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  FrameworkElement element = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &element) < 0) return nullptr;

  js_value_t *result = nullptr;

  try {
    if (argc == 1) {
      result = bare_win_ui__from_double(env, element.Height());
    } else {
      double height;
      if (!bare_win_ui__read_double(env, argv[1], "height", &height)) return nullptr;

      element.Height(height);
    }
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

static void
bare_win_ui_framework_element_height_typed(js_value_t *receiver, uint32_t bare_tag, double value, js_typed_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_typed_callback_info(info, NULL, (void **) &state);
  assert(err == 0);

  FrameworkElement element = nullptr;
  if (!bare_win_ui__read_typed(info, state, bare_tag, &element)) return;

  try {
    element.Height(value);
  } catch (hresult_error const &error) {
    bare_win_ui__throw_typed_error(info, error);
  }
}

BARE_WIN_UI_PROPERTY(
  bare_win_ui_framework_element_resources,
  FrameworkElement,
  bare_win_ui__from_object(env, state, self.Resources()),
  ResourceDictionary value = nullptr;
  if (!bare_win_ui__read_nullable(env, state, argv[1], "resources", &value)) return nullptr;

  self.Resources(value);
)

BARE_WIN_UI_EVENTS(
  bare_win_ui_framework_element_listen,
  FrameworkElement,
  BARE_WIN_UI_EVENT(ActualThemeChanged, "actualThemeChanged")
  BARE_WIN_UI_EVENT(Loaded, "loaded")
)

BARE_WIN_UI_PROPERTY(
  bare_win_ui_framework_element_min_width,
  FrameworkElement,
  bare_win_ui__from_double(env, self.MinWidth()),
  double value;
  if (!bare_win_ui__read_double(env, argv[1], "minWidth", &value)) return nullptr;

  self.MinWidth(value);
)

BARE_WIN_UI_PROPERTY(
  bare_win_ui_framework_element_min_height,
  FrameworkElement,
  bare_win_ui__from_double(env, self.MinHeight()),
  double value;
  if (!bare_win_ui__read_double(env, argv[1], "minHeight", &value)) return nullptr;

  self.MinHeight(value);
)

static js_value_t *
bare_win_ui_framework_element_actual_width(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 1;
  js_value_t *argv[1];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1);

  FrameworkElement element = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &element) < 0) return nullptr;

  js_value_t *result = nullptr;

  try {
    result = bare_win_ui__from_double(env, element.ActualWidth());
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

static js_value_t *
bare_win_ui_framework_element_actual_height(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 1;
  js_value_t *argv[1];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1);

  FrameworkElement element = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &element) < 0) return nullptr;

  js_value_t *result = nullptr;

  try {
    result = bare_win_ui__from_double(env, element.ActualHeight());
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

static js_value_t *
bare_win_ui_framework_element_requested_theme(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  FrameworkElement element = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &element) < 0) return nullptr;

  js_value_t *result = nullptr;

  try {
    if (argc == 1) {
      result = bare_win_ui__from_int32(env, int32_t(element.RequestedTheme()));
    } else {
      int32_t theme;
      if (!bare_win_ui__read_int32(env, argv[1], "theme", &theme)) return nullptr;

      element.RequestedTheme(static_cast<ElementTheme>(theme));
    }
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

static js_value_t *
bare_win_ui_framework_element_actual_theme(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 1;
  js_value_t *argv[1];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1);

  FrameworkElement element = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &element) < 0) return nullptr;

  js_value_t *result;

  try {
    result = bare_win_ui__from_int32(env, int32_t(element.ActualTheme()));
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

static js_value_t *
bare_win_ui_framework_element_parent(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 1;
  js_value_t *argv[1];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1);

  FrameworkElement element = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &element) < 0) return nullptr;

  js_value_t *result = nullptr;

  try {
    result = bare_win_ui__from_object(env, state, element.Parent());
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

static js_value_t *
bare_win_ui_framework_element_vertical_alignment(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  FrameworkElement element = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &element) < 0) return nullptr;

  js_value_t *result = nullptr;

  try {
    if (argc == 1) {
      err = js_create_int32(env, int32_t(element.VerticalAlignment()), &result);
      assert(err == 0);
    } else {
      int32_t alignment;
      if (!bare_win_ui__read_int32(env, argv[1], "alignment", &alignment)) return nullptr;

      element.VerticalAlignment(VerticalAlignment(alignment));
    }
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

static js_value_t *
bare_win_ui_framework_element_horizontal_alignment(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  FrameworkElement element = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &element) < 0) return nullptr;

  js_value_t *result = nullptr;

  try {
    if (argc == 1) {
      err = js_create_int32(env, int32_t(element.HorizontalAlignment()), &result);
      assert(err == 0);
    } else {
      int32_t alignment;
      if (!bare_win_ui__read_int32(env, argv[1], "alignment", &alignment)) return nullptr;

      element.HorizontalAlignment(HorizontalAlignment(alignment));
    }
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}
