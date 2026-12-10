const EventEmitter = require('bare-events')
const binding = require('../binding')
const registry = require('bare-winrt-registry')
const events = require('./events')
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

  _newListener(name) {
    events.added(this, name)
  }

  _removeListener(name) {
    events.removed(this, name)
  }

  _init() {
    throw new TypeError(`${this.constructor.name.replace(/^WinUI/, '')} cannot be constructed`)
  }

  _onevent(name, args) {
    const { Args } = this.constructor._events[name]

    this.emit(name, wrap(Args, args))
  }
}
