const binding = require('../binding')
const GObject = require('./object')
const wrap = require('./wrap')

module.exports = exports = class GTKLayoutChild extends GObject {
  get childWidget() {
    // Required here, as a widget requires its layout manager, which requires
    // this.
    const GTKWidget = require('./widget')

    return wrap(GTKWidget, binding.layoutChildChildWidget(this._tag))
  }
}

wrap.register('GtkLayoutChild', exports)
