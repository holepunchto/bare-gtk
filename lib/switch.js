const binding = require('../binding')
const GTKWidget = require('./widget')
const wrap = require('./wrap')

module.exports = exports = class GTKSwitch extends GTKWidget {
  static _events = {
    ...GTKWidget._events,
    'notify::active': binding.SWITCH_EVENT_NOTIFY_ACTIVE
  }

  _init() {
    return binding.switchInit()
  }

  get active() {
    return binding.switchActive(this._tag)
  }

  set active(value) {
    binding.switchActive(this._tag, value)
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: GTKSwitch }
    }
  }
}

wrap.register('GtkSwitch', exports)
