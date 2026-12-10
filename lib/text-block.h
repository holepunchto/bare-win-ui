#pragma once

#include <assert.h>
#include <js.h>

#include "bridging.h"

static js_value_t *
bare_win_ui_text_block_init(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  js_value_t *result;

  try {
    result = bare_win_ui__from_object(env, state, TextBlock());
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

static js_value_t *
bare_win_ui_text_block_text(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  TextBlock text_block = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &text_block) < 0) return nullptr;

  js_value_t *result = nullptr;

  try {
    if (argc == 1) {
      result = bare_win_ui__from_string(env, text_block.Text());
    } else {
      hstring text;
      if (!bare_win_ui__read_string(env, argv[1], "text", &text)) return nullptr;

      text_block.Text(text);
    }
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

static js_value_t *
bare_win_ui_text_block_font_size(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  TextBlock text_block = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &text_block) < 0) return nullptr;

  js_value_t *result = nullptr;

  try {
    if (argc == 1) {
      result = bare_win_ui__from_double(env, text_block.FontSize());
    } else {
      double font_size;
      if (!bare_win_ui__read_double(env, argv[1], "font_size", &font_size)) return nullptr;

      text_block.FontSize(font_size);
    }
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

// A line height of zero means the height of the font, which is how the property
// is reset.
static js_value_t *
bare_win_ui_text_block_line_height(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  TextBlock text_block = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &text_block) < 0) return nullptr;

  js_value_t *result = nullptr;

  try {
    if (argc == 1) {
      result = bare_win_ui__from_double(env, text_block.LineHeight());
    } else {
      double height;
      if (!bare_win_ui__read_double(env, argv[1], "lineHeight", &height)) return nullptr;

      text_block.LineHeight(height);
    }
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

static js_value_t *
bare_win_ui_text_block_font_family(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  TextBlock text_block = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &text_block) < 0) return nullptr;

  js_value_t *result = nullptr;

  try {
    if (argc == 1) {
      result = bare_win_ui__from_object(env, state, text_block.FontFamily());
    } else {
      FontFamily font_family = nullptr;
      if (!bare_win_ui__read_nullable(env, state, argv[1], "font_family", &font_family)) return nullptr;

      text_block.FontFamily(font_family);
    }
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

static js_value_t *
bare_win_ui_text_block_foreground(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  TextBlock text_block = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &text_block) < 0) return nullptr;

  js_value_t *result = nullptr;

  try {
    if (argc == 1) {
      result = bare_win_ui__from_object(env, state, text_block.Foreground());
    } else {
      Brush foreground = nullptr;
      if (!bare_win_ui__read_nullable(env, state, argv[1], "foreground", &foreground)) return nullptr;

      text_block.Foreground(foreground);
    }
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

static js_value_t *
bare_win_ui_text_block_text_alignment(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  TextBlock text_block = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &text_block) < 0) return nullptr;

  js_value_t *result = nullptr;

  try {
    if (argc == 1) {
      result = bare_win_ui__from_int32(env, int32_t(text_block.TextAlignment()));
    } else {
      int32_t text_alignment;
      if (!bare_win_ui__read_int32(env, argv[1], "text_alignment", &text_alignment)) return nullptr;

      text_block.TextAlignment(TextAlignment(text_alignment));
    }
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

static js_value_t *
bare_win_ui_text_block_text_wrapping(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  TextBlock text_block = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &text_block) < 0) return nullptr;

  js_value_t *result = nullptr;

  try {
    if (argc == 1) {
      result = bare_win_ui__from_int32(env, int32_t(text_block.TextWrapping()));
    } else {
      int32_t text_wrapping;
      if (!bare_win_ui__read_int32(env, argv[1], "text_wrapping", &text_wrapping)) return nullptr;

      text_block.TextWrapping(TextWrapping(text_wrapping));
    }
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

static js_value_t *
bare_win_ui_text_block_inlines(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 1;
  js_value_t *argv[1];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1);

  TextBlock text_block = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &text_block) < 0) return nullptr;

  js_value_t *result = nullptr;

  try {
    result = bare_win_ui__from_object(env, state, text_block.Inlines());
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

static js_value_t *
bare_win_ui_text_block_max_lines(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  TextBlock text_block = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &text_block) < 0) return nullptr;

  js_value_t *result = nullptr;

  try {
    if (argc == 1) {
      result = bare_win_ui__from_int32(env, text_block.MaxLines());
    } else {
      int32_t max_lines;
      if (!bare_win_ui__read_int32(env, argv[1], "max_lines", &max_lines)) return nullptr;

      text_block.MaxLines(max_lines);
    }
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

static js_value_t *
bare_win_ui_text_block_text_trimming(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  TextBlock text_block = nullptr;
  if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &text_block) < 0) return nullptr;

  js_value_t *result = nullptr;

  try {
    if (argc == 1) {
      result = bare_win_ui__from_int32(env, int32_t(text_block.TextTrimming()));
    } else {
      int32_t trimming;
      if (!bare_win_ui__read_int32(env, argv[1], "trimming", &trimming)) return nullptr;

      text_block.TextTrimming(TextTrimming(trimming));
    }
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  return result;
}

BARE_WIN_UI_PROPERTY(
  bare_win_ui_text_block_line_stacking_strategy,
  TextBlock,
  bare_win_ui__from_int32(env, int32_t(self.LineStackingStrategy())),
  LineStackingStrategy value;
  if (!bare_win_ui__read_enum(env, argv[1], "lineStackingStrategy", &value)) return nullptr;

  self.LineStackingStrategy(value);
)
