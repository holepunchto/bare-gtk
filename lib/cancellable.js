const binding = require('../binding')
const GObject = require('./object')
const wrap = require('./wrap')

module.exports = exports = class GCancellable extends GObject {
  _init(opts) {
    return binding.cancellableInit()
  }

  cancel() {
    binding.cancellableCancel(this._tag)

    return this
  }

  isCancelled() {
    return binding.cancellableIsCancelled(this._tag)
  }
}

wrap.register('GCancellable', exports)
