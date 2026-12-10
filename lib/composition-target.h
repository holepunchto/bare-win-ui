#pragma once

#include <assert.h>
#include <js.h>

#include "bridging.h"

// Every member of `CompositionTarget` is static, its events included, so the
// class itself is what listens.
BARE_WIN_UI_FUNCTION(
  bare_win_ui_composition_target_listen,
  3,
  bare_win_ui_events_t *events;
  err = js_get_value_external(env, argv[0], (void **) &events);
  assert(err == 0);

  hstring name;
  if (!bare_win_ui__read_string(env, argv[1], "name", &name)) return nullptr;

  bool on;
  if (!bare_win_ui__read_bool(env, argv[2], "on", &on)) return nullptr;

  if (name != L"rendering") {
    err = js_throw_errorf(env, nullptr, "Unknown event '%s'", to_string(name).c_str());
    assert(err == 0);

    return nullptr;
  }

  if (!on) events->listeners.erase("rendering");
  else if (events->listeners.count("rendering") == 0) {
    events->listeners.emplace("rendering", bare_win_ui__keep(CompositionTarget::Rendering(auto_revoke, [events](auto const &, auto const &args) { bare_win_ui__dispatch(events, "rendering", args); })));
  }
)
