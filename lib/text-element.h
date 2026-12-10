#pragma once

#include <assert.h>
#include <js.h>

#include "bridging.h"

BARE_WIN_UI_PROPERTY(
  bare_win_ui_text_element_font_size,
  TextElement,
  bare_win_ui__from_double(env, self.FontSize()),
  double value;
  if (!bare_win_ui__read_double(env, argv[1], "fontSize", &value)) return nullptr;

  self.FontSize(value);
)

BARE_WIN_UI_PROPERTY(
  bare_win_ui_text_element_text_decorations,
  TextElement,
  bare_win_ui__from_double(env, double(self.TextDecorations())),
  winrt::Windows::UI::Text::TextDecorations value;
  if (!bare_win_ui__read_enum(env, argv[1], "textDecorations", &value)) return nullptr;

  self.TextDecorations(value);
)

BARE_WIN_UI_PROPERTY(
  bare_win_ui_text_element_character_spacing,
  TextElement,
  bare_win_ui__from_int32(env, self.CharacterSpacing()),
  int32_t value;
  if (!bare_win_ui__read_int32(env, argv[1], "characterSpacing", &value)) return nullptr;

  self.CharacterSpacing(value);
)

BARE_WIN_UI_PROPERTY(
  bare_win_ui_text_element_font_family,
  TextElement,
  bare_win_ui__from_object(env, state, self.FontFamily()),
  FontFamily value = nullptr;
  if (!bare_win_ui__read_nullable(env, state, argv[1], "fontFamily", &value)) return nullptr;

  self.FontFamily(value);
)

BARE_WIN_UI_PROPERTY(
  bare_win_ui_text_element_font_weight,
  TextElement,
  bare_win_ui__from_fields(env, {{"weight", double(self.FontWeight().Weight)}}),
  winrt::Windows::UI::Text::FontWeight value;
  if (!bare_win_ui__read_fields(env, argv[1], "fontWeight", std::pair{"weight", &value.Weight})) return nullptr;

  self.FontWeight(value);
)

BARE_WIN_UI_PROPERTY(
  bare_win_ui_text_element_font_style,
  TextElement,
  bare_win_ui__from_double(env, double(self.FontStyle())),
  winrt::Windows::UI::Text::FontStyle value;
  if (!bare_win_ui__read_enum(env, argv[1], "fontStyle", &value)) return nullptr;

  self.FontStyle(value);
)

BARE_WIN_UI_PROPERTY(
  bare_win_ui_text_element_foreground,
  TextElement,
  bare_win_ui__from_object(env, state, self.Foreground()),
  Brush value = nullptr;
  if (!bare_win_ui__read_nullable(env, state, argv[1], "foreground", &value)) return nullptr;

  self.Foreground(value);
)

BARE_WIN_UI_FUNCTION(
  bare_win_ui_run_init,
  0,
  result = bare_win_ui__from_object(env, state, Run());
)

BARE_WIN_UI_PROPERTY(
  bare_win_ui_run_text,
  Run,
  bare_win_ui__from_string(env, self.Text()),
  hstring value;
  if (!bare_win_ui__read_string(env, argv[1], "text", &value)) return nullptr;

  self.Text(value);
)
