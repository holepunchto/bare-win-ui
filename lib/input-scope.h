#pragma once

#include <assert.h>
#include <js.h>

#include "bridging.h"

BARE_WIN_UI_FUNCTION(
  bare_win_ui_input_scope_init,
  0,
  result = bare_win_ui__from_object(env, state, InputScope());
)

BARE_WIN_UI_GETTER(
  bare_win_ui_input_scope_names,
  InputScope,
  bare_win_ui__from_object(env, state, self.Names())
)

BARE_WIN_UI_FUNCTION(
  bare_win_ui_input_scope_name_init,
  1,
  if (argc == 0) {
    result = bare_win_ui__from_object(env, state, InputScopeName());
  } else {
    InputScopeNameValue value;
    if (!bare_win_ui__read_enum(env, argv[0], "nameValue", &value)) return nullptr;

    result = bare_win_ui__from_object(env, state, InputScopeName(value));
  }
)

BARE_WIN_UI_PROPERTY(
  bare_win_ui_input_scope_name_name_value,
  InputScopeName,
  bare_win_ui__from_double(env, double(self.NameValue())),
  InputScopeNameValue value;
  if (!bare_win_ui__read_enum(env, argv[1], "nameValue", &value)) return nullptr;

  self.NameValue(value);
)

// The names of an input scope are a vector that WinRT hands out without a
// runtime class of its own.
BARE_WIN_UI_GETTER(
  bare_win_ui_input_scope_name_vector_size,
  winrt::Windows::Foundation::Collections::IVector<InputScopeName>,
  bare_win_ui__from_uint32(env, self.Size())
)

BARE_WIN_UI_METHOD(
  bare_win_ui_input_scope_name_vector_get_at,
  winrt::Windows::Foundation::Collections::IVector<InputScopeName>,
  1,
  uint32_t index;
  if (!bare_win_ui__read_uint32(env, argv[1], "index", &index)) return nullptr;

  result = bare_win_ui__from_object(env, state, self.GetAt(index));
)

BARE_WIN_UI_METHOD(
  bare_win_ui_input_scope_name_vector_index_of,
  winrt::Windows::Foundation::Collections::IVector<InputScopeName>,
  1,
  InputScopeName value = nullptr;
  if (!bare_win_ui__read_nullable(env, state, argv[1], "value", &value)) return nullptr;

  uint32_t index;

  if (self.IndexOf(value, index)) result = bare_win_ui__from_uint32(env, index);
  else result = bare_win_ui__from_null(env);
)

BARE_WIN_UI_METHOD(
  bare_win_ui_input_scope_name_vector_append,
  winrt::Windows::Foundation::Collections::IVector<InputScopeName>,
  1,
  InputScopeName value = nullptr;
  if (!bare_win_ui__read_nullable(env, state, argv[1], "value", &value)) return nullptr;

  self.Append(value);
)

BARE_WIN_UI_METHOD(
  bare_win_ui_input_scope_name_vector_insert_at,
  winrt::Windows::Foundation::Collections::IVector<InputScopeName>,
  2,
  uint32_t index;
  if (!bare_win_ui__read_uint32(env, argv[1], "index", &index)) return nullptr;

  InputScopeName value = nullptr;
  if (!bare_win_ui__read_nullable(env, state, argv[2], "value", &value)) return nullptr;

  self.InsertAt(index, value);
)

BARE_WIN_UI_METHOD(
  bare_win_ui_input_scope_name_vector_remove_at,
  winrt::Windows::Foundation::Collections::IVector<InputScopeName>,
  1,
  uint32_t index;
  if (!bare_win_ui__read_uint32(env, argv[1], "index", &index)) return nullptr;

  self.RemoveAt(index);
)

BARE_WIN_UI_METHOD(
  bare_win_ui_input_scope_name_vector_clear,
  winrt::Windows::Foundation::Collections::IVector<InputScopeName>,
  0,
  self.Clear();
)
