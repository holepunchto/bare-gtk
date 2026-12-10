const EventEmitter = require('bare-events')
const binding = require('../binding')
const registry = require('bare-gobject-registry')
const events = require('./events')
const wrap = require('./wrap')

module.exports = exports = class GObject extends EventEmitter {
  constructor(opts = {}) {
    super()

    const { tag = null } = opts

    const created = tag === null ? this._init(opts) : tag

    this._tag = typeof created === 'number' ? created : binding.adopt(created)

    this._token = binding.claim(this._tag, this)

    this._mask = 0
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

  _init(opts) {
    throw new TypeError(`${this.constructor.name} cannot be constructed directly`)
  }

  _eventMask(mask) {
    binding.objectEventMask(this._tag, mask)
  }
}

wrap.register('GObject', exports)
