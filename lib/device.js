const binding = require('../binding')
const GObject = require('./object')
const wrap = require('./wrap')

module.exports = exports = class GDKDevice extends GObject {
  get source() {
    return binding.deviceSource(this._tag)
  }
}

wrap.register('GdkDevice', exports)
