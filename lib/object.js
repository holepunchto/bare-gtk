const EventEmitter = require('bare-events')
const binding = require('../binding')
const registry = require('bare-gobject-registry')
const observe = require('./events')
const wrap = require('./wrap')

module.exports = exports = class GObject extends EventEmitter {
  constructor(opts = {}) {
    super()

    const { tag = null } = opts

    const created = tag === null ? this._init(opts) : tag

    this._tag = typeof created === 'number' ? created : binding.adopt(created)

    this._token = binding.claim(this._tag, this)

    observe(this)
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

  _init(opts) {
    throw new TypeError(`${this.constructor.name} cannot be constructed directly`)
  }

  _eventMask(mask) {
    binding.objectEventMask(this._tag, mask)
  }
}

wrap.register('GObject', exports)
