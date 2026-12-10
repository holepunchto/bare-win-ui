#pragma once

#include <assert.h>
#include <js.h>

#include "bridging.h"

BARE_WIN_UI_EVENTS(
  bare_win_ui_scroll_viewer_listen,
  ScrollViewer,
  BARE_WIN_UI_EVENT(ViewChanged, "viewChanged")
)

static js_value_t *
bare_win_ui_scroll_viewer_init(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  js_value_t *result;

  try {
    result = bare_win_ui__from_object(env, state, ScrollViewer());
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

static js_value_t *
bare_win_ui_scroll_viewer_horizontal_offset(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 1;
  js_value_t *argv[1];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1);

  ScrollViewer viewer = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &viewer) < 0) return nullptr;

  js_value_t *result = nullptr;

  try {
    result = bare_win_ui__from_double(env, viewer.HorizontalOffset());
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

static js_value_t *
bare_win_ui_scroll_viewer_vertical_offset(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 1;
  js_value_t *argv[1];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1);

  ScrollViewer viewer = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &viewer) < 0) return nullptr;

  js_value_t *result = nullptr;

  try {
    result = bare_win_ui__from_double(env, viewer.VerticalOffset());
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

static js_value_t *
bare_win_ui_scroll_viewer_extent_width(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 1;
  js_value_t *argv[1];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1);

  ScrollViewer viewer = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &viewer) < 0) return nullptr;

  js_value_t *result = nullptr;

  try {
    result = bare_win_ui__from_double(env, viewer.ExtentWidth());
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

static js_value_t *
bare_win_ui_scroll_viewer_extent_height(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 1;
  js_value_t *argv[1];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1);

  ScrollViewer viewer = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &viewer) < 0) return nullptr;

  js_value_t *result = nullptr;

  try {
    result = bare_win_ui__from_double(env, viewer.ExtentHeight());
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

static js_value_t *
bare_win_ui_scroll_viewer_viewport_width(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 1;
  js_value_t *argv[1];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1);

  ScrollViewer viewer = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &viewer) < 0) return nullptr;

  js_value_t *result = nullptr;

  try {
    result = bare_win_ui__from_double(env, viewer.ViewportWidth());
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

static js_value_t *
bare_win_ui_scroll_viewer_viewport_height(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 1;
  js_value_t *argv[1];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1);

  ScrollViewer viewer = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &viewer) < 0) return nullptr;

  js_value_t *result = nullptr;

  try {
    result = bare_win_ui__from_double(env, viewer.ViewportHeight());
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

static js_value_t *
bare_win_ui_scroll_viewer_scrollable_width(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 1;
  js_value_t *argv[1];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1);

  ScrollViewer viewer = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &viewer) < 0) return nullptr;

  js_value_t *result = nullptr;

  try {
    result = bare_win_ui__from_double(env, viewer.ScrollableWidth());
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

static js_value_t *
bare_win_ui_scroll_viewer_scrollable_height(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 1;
  js_value_t *argv[1];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1);

  ScrollViewer viewer = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &viewer) < 0) return nullptr;

  js_value_t *result = nullptr;

  try {
    result = bare_win_ui__from_double(env, viewer.ScrollableHeight());
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

// `ChangeView` has an overload with `disableAnimation` and one without.
BARE_WIN_UI_METHOD(
  bare_win_ui_scroll_viewer_change_view,
  ScrollViewer,
  4,
  IReference<double> horizontal = nullptr;
  if (!bare_win_ui__read_optional<double>(env, argv[1], "horizontalOffset", &horizontal)) return nullptr;

  IReference<double> vertical = nullptr;
  if (!bare_win_ui__read_optional<double>(env, argv[2], "verticalOffset", &vertical)) return nullptr;

  IReference<float> zoom = nullptr;
  if (!bare_win_ui__read_optional<float>(env, argv[3], "zoomFactor", &zoom)) return nullptr;

  if (argc == 4) {
    result = bare_win_ui__from_boolean(env, self.ChangeView(horizontal, vertical, zoom));
  } else {
    bool disable_animation;
    if (!bare_win_ui__read_bool(env, argv[4], "disableAnimation", &disable_animation)) return nullptr;

    result = bare_win_ui__from_boolean(env, self.ChangeView(horizontal, vertical, zoom, disable_animation));
  }
)

static js_value_t *
bare_win_ui_scroll_viewer_horizontal_scroll_mode(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  ScrollViewer viewer = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &viewer) < 0) return nullptr;

  js_value_t *result = nullptr;

  try {
    if (argc == 1) {
      result = bare_win_ui__from_int32(env, int32_t(viewer.HorizontalScrollMode()));
    } else {
      int32_t value;
      if (!bare_win_ui__read_int32(env, argv[1], "horizontalScrollMode", &value)) return nullptr;

      viewer.HorizontalScrollMode(ScrollMode(value));
    }
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

static js_value_t *
bare_win_ui_scroll_viewer_vertical_scroll_mode(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  ScrollViewer viewer = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &viewer) < 0) return nullptr;

  js_value_t *result = nullptr;

  try {
    if (argc == 1) {
      result = bare_win_ui__from_int32(env, int32_t(viewer.VerticalScrollMode()));
    } else {
      int32_t value;
      if (!bare_win_ui__read_int32(env, argv[1], "verticalScrollMode", &value)) return nullptr;

      viewer.VerticalScrollMode(ScrollMode(value));
    }
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

static js_value_t *
bare_win_ui_scroll_viewer_horizontal_scroll_bar_visibility(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  ScrollViewer viewer = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &viewer) < 0) return nullptr;

  js_value_t *result = nullptr;

  try {
    if (argc == 1) {
      result = bare_win_ui__from_int32(env, int32_t(viewer.HorizontalScrollBarVisibility()));
    } else {
      int32_t value;
      if (!bare_win_ui__read_int32(env, argv[1], "horizontalScrollBarVisibility", &value)) return nullptr;

      viewer.HorizontalScrollBarVisibility(ScrollBarVisibility(value));
    }
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

static js_value_t *
bare_win_ui_scroll_viewer_vertical_scroll_bar_visibility(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  ScrollViewer viewer = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &viewer) < 0) return nullptr;

  js_value_t *result = nullptr;

  try {
    if (argc == 1) {
      result = bare_win_ui__from_int32(env, int32_t(viewer.VerticalScrollBarVisibility()));
    } else {
      int32_t value;
      if (!bare_win_ui__read_int32(env, argv[1], "verticalScrollBarVisibility", &value)) return nullptr;

      viewer.VerticalScrollBarVisibility(ScrollBarVisibility(value));
    }
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}
