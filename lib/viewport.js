const binding = require('../binding')
const GTKAdjustment = require('./adjustment')
const GTKWidget = require('./widget')
const wrap = require('./wrap')

module.exports = exports = class GTKViewport extends GTKWidget {
  // A wrapper of an existing viewport is made from its tag alone.
  constructor(hadjustment, vadjustment) {
    super(
      hadjustment === null || hadjustment instanceof GTKAdjustment
        ? { hadjustment, vadjustment }
        : hadjustment
    )
  }

  _init({ hadjustment, vadjustment }) {
    return binding.viewportInit(
      hadjustment === null ? null : hadjustment._tag,
      vadjustment === null ? null : vadjustment._tag
    )
  }

  get child() {
    return wrap(GTKWidget, binding.viewportChild(this._tag))
  }

  set child(child) {
    binding.viewportChild(this._tag, child === null ? null : child._tag)
  }

  get hscrollPolicy() {
    return binding.viewportHscrollPolicy(this._tag)
  }

  set hscrollPolicy(policy) {
    binding.viewportHscrollPolicy(this._tag, policy)
  }

  get vscrollPolicy() {
    return binding.viewportVscrollPolicy(this._tag)
  }

  set vscrollPolicy(policy) {
    binding.viewportVscrollPolicy(this._tag, policy)
  }
}

wrap.register('GtkViewport', exports)
