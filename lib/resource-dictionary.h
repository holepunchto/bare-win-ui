#pragma once

#include <assert.h>
#include <js.h>

#include "bridging.h"

BARE_WIN_UI_FUNCTION(
  bare_win_ui_resource_dictionary_init,
  0,
  result = bare_win_ui__from_object(env, state, ResourceDictionary());
)

BARE_WIN_UI_GETTER(
  bare_win_ui_resource_dictionary_size,
  ResourceDictionary,
  bare_win_ui__from_uint32(env, self.Size())
)

BARE_WIN_UI_METHOD(
  bare_win_ui_resource_dictionary_lookup,
  ResourceDictionary,
  1,
  IInspectable key;
  if (!bare_win_ui__read_inspectable(env, state, argv[1], "key", &key)) return nullptr;

  result = bare_win_ui__from_inspectable(env, state, self.Lookup(key));
)

BARE_WIN_UI_METHOD(
  bare_win_ui_resource_dictionary_has_key,
  ResourceDictionary,
  1,
  IInspectable key;
  if (!bare_win_ui__read_inspectable(env, state, argv[1], "key", &key)) return nullptr;

  result = bare_win_ui__from_boolean(env, self.HasKey(key));
)

BARE_WIN_UI_METHOD(
  bare_win_ui_resource_dictionary_insert,
  ResourceDictionary,
  2,
  IInspectable key;
  if (!bare_win_ui__read_inspectable(env, state, argv[1], "key", &key)) return nullptr;

  IInspectable value;
  if (!bare_win_ui__read_inspectable(env, state, argv[2], "value", &value)) return nullptr;

  result = bare_win_ui__from_boolean(env, self.Insert(key, value));
)

BARE_WIN_UI_METHOD(
  bare_win_ui_resource_dictionary_remove,
  ResourceDictionary,
  1,
  IInspectable key;
  if (!bare_win_ui__read_inspectable(env, state, argv[1], "key", &key)) return nullptr;

  self.Remove(key);
)

BARE_WIN_UI_METHOD(
  bare_win_ui_resource_dictionary_clear,
  ResourceDictionary,
  0,
  self.Clear();
)
