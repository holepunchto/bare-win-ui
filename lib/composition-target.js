const EventEmitter = require('bare-events')
const binding = require('../binding')
const wrap = require('./wrap')
const WinUIRenderingEventArgs = require('./rendering-event-args')

const emitter = new EventEmitter()

let subscription = null

function listen(on) {
  if (subscription === null) subscription = binding.events(exports)

  binding.compositionTargetListen(subscription, 'rendering', on)
}

emitter
  .on('newListener', (name) => {
    if (name === 'rendering' && emitter.listenerCount(name) === 0) listen(true)
  })
  .on('removeListener', (name) => {
    if (name === 'rendering' && emitter.listenerCount(name) === 0) listen(false)
  })

module.exports = exports = class WinUICompositionTarget {
  constructor() {
    throw new TypeError('CompositionTarget cannot be constructed')
  }

  static on(name, fn) {
    emitter.on(name, fn)
    return this
  }

  static once(name, fn) {
    emitter.once(name, fn)
    return this
  }

  static off(name, fn) {
    emitter.off(name, fn)
    return this
  }

  static _onevent(name, args) {
    emitter.emit(name, wrap(WinUIRenderingEventArgs, args))
  }
}
