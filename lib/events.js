const binding = require('../binding')

// WinRT is only asked to report an event while something listens to it.
module.exports = exports = function observe(target) {
  const events = target.constructor._events

  if (events === undefined) return

  target._listening = new Set()

  target._observers = {
    newListener(name) {
      if (name in events === false || target.listenerCount(name) !== 0) return

      listen(target, name, true)
    },
    removeListener(name) {
      if (name in events === false || target.listenerCount(name) !== 0) return

      listen(target, name, false)
    }
  }

  exports.resume(target)
}

// The events a class declares, each with the function of the binding that
// listens to it and the class of its event args. A class spreads in those of
// its base, as an event is an event of every subclass too.
exports.declare = function declare(listen, events) {
  const declared = {}

  for (const [name, Args] of Object.entries(events)) declared[name] = { listen, Args }

  return declared
}

// Put back the observers that `removeAllListeners()` took away.
exports.resume = function resume(target) {
  const observers = target._observers

  if (observers === undefined) return

  for (const [name, observer] of Object.entries(observers)) {
    if (!target.listeners(name).includes(observer)) target.on(name, observer)
  }
}

// WinRT can report to an object with a listener at any time, so its wrapper is
// kept until it has none.
const observed = new Set()

function listen(target, name, on) {
  if (target._subscription === undefined) target._subscription = binding.events(target)

  const { listen } = target.constructor._events[name]

  listen(target._tag, target._subscription, name, on)

  if (on) target._listening.add(name)
  else target._listening.delete(name)

  if (target._listening.size === 0) observed.delete(target)
  else observed.add(target)
}
