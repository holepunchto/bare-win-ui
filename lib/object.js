const EventEmitter = require('bare-events')
const binding = require('../binding')
const registry = require('bare-winrt-registry')
const observe = require('./events')
const wrap = require('./wrap')

// The tag of the object being wrapped, which the constructor takes in place of
// creating an object.
let wrapping = null

module.exports = exports = class WinUIObject extends EventEmitter {
  constructor(...args) {
    super()

    let tag = wrapping

    wrapping = null

    if (tag === null) {
      const created = this._init(...args)

      tag = typeof created === 'number' ? created : binding.adopt(created)
    }

    this._tag = tag

    this._token = binding.claim(this._tag, this)

    observe(this)
  }

  static _wrap(tag) {
    wrapping = tag

    try {
      return new this()
    } finally {
      wrapping = null
    }
  }

  get [registry.tag]() {
    return this._tag
  }

  get [registry.handle]() {
    return binding.handle(this._tag)
  }

  removeAllListeners(...args) {
    super.removeAllListeners(...args)

    observe.resume(this)

    return this
  }

  _init() {
    throw new TypeError(`${this.constructor.name.replace(/^WinUI/, '')} cannot be constructed`)
  }

  _onevent(name, args) {
    const { Args } = this.constructor._events[name]

    this.emit(name, wrap(Args, args))
  }
}
