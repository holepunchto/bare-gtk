const binding = require('../binding')
const GTKWidget = require('./widget')
const GTKAdjustment = require('./adjustment')
const wrap = require('./wrap')

module.exports = exports = class GTKScrolledWindow extends GTKWidget {
  _init() {
    return binding.scrolledWindowInit()
  }

  get child() {
    return wrap(GTKWidget, binding.scrolledWindowChild(this._tag))
  }

  set child(child) {
    binding.scrolledWindowChild(this._tag, child === null ? null : child._tag)
  }

  get hadjustment() {
    return wrap(GTKAdjustment, binding.scrolledWindowAdjustment(this._tag, true))
  }

  set hadjustment(adjustment) {
    binding.scrolledWindowAdjustment(this._tag, true, adjustment === null ? null : adjustment._tag)
  }

  get vadjustment() {
    return wrap(GTKAdjustment, binding.scrolledWindowAdjustment(this._tag, false))
  }

  set vadjustment(adjustment) {
    binding.scrolledWindowAdjustment(this._tag, false, adjustment === null ? null : adjustment._tag)
  }

  get hscrollbarPolicy() {
    return binding.scrolledWindowPolicy(this._tag, true)
  }

  set hscrollbarPolicy(policy) {
    binding.scrolledWindowPolicy(this._tag, true, policy)
  }

  get vscrollbarPolicy() {
    return binding.scrolledWindowPolicy(this._tag, false)
  }

  set vscrollbarPolicy(policy) {
    binding.scrolledWindowPolicy(this._tag, false, policy)
  }
}

wrap.register('GtkScrolledWindow', exports)
