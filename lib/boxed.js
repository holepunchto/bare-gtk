const binding = require('../binding')
const registry = require('bare-gobject-registry')

module.exports = exports = class GBoxed {
  constructor(opts = {}) {
    const { tag = null } = opts

    this._tag = tag === null ? this._init(opts) : tag
    this._token = binding.claim(this._tag, this)
  }

  get [registry.tag]() {
    return this._tag
  }

  get [registry.handle]() {
    return binding.handle(this._tag)
  }

  _init(opts) {
    throw new TypeError(`${this.constructor.name} cannot be constructed directly`)
  }
}
