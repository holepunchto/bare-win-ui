const binding = require('../binding')

// WinRT is only asked to report an event while something listens to it. Both
// hooks run while the listener is not in the list.
exports.added = function added(target, name) {
  if (declares(target, name) === false || target.listenerCount(name) !== 0) return

  listen(target, name, true)
}

exports.removed = function removed(target, name) {
  if (declares(target, name) === false || target.listenerCount(name) !== 0) return

  listen(target, name, false)
}

function declares(target, name) {
  const events = target.constructor._events

  return events !== undefined && name in events
}

// The events a class declares, each with the function of the binding that
// listens to it and the class of its event args. A class spreads in those of
// its base, as an event is an event of every subclass too.
exports.declare = function declare(listen, events) {
  const declared = {}

  for (const [name, Args] of Object.entries(events)) declared[name] = { listen, Args }

  return declared
}

// WinRT can report to an object with a listener at any time, so its wrapper is
// kept until it has none.
const observed = new Set()

function listen(target, name, on) {
  if (target._subscription === undefined) target._subscription = binding.events(target)

  const { listen } = target.constructor._events[name]

  listen(target._tag, target._subscription, name, on)

  if (target._listening === undefined) target._listening = new Set()

  if (on) target._listening.add(name)
  else target._listening.delete(name)

  if (target._listening.size === 0) observed.delete(target)
  else observed.add(target)
}
