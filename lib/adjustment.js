const binding = require('../binding')
const GObject = require('./object')
const wrap = require('./wrap')

module.exports = exports = class GTKAdjustment extends GObject {
  static _events = {
    valueChanged: binding.ADJUSTMENT_EVENT_VALUE_CHANGED
  }

  // A wrapper of an existing adjustment is made from its tag alone.
  constructor(value, lower, upper, stepIncrement, pageIncrement, pageSize) {
    super(
      typeof value === 'object' && value !== null
        ? value
        : { value, lower, upper, stepIncrement, pageIncrement, pageSize }
    )
  }

  _init({ value, lower, upper, stepIncrement, pageIncrement, pageSize }) {
    return binding.adjustmentInit(value, lower, upper, stepIncrement, pageIncrement, pageSize)
  }

  get value() {
    return binding.adjustmentValue(this._tag)
  }

  set value(value) {
    binding.adjustmentValue(this._tag, value)
  }

  get upper() {
    return binding.adjustmentUpper(this._tag)
  }

  set upper(value) {
    binding.adjustmentUpper(this._tag, value)
  }
}

wrap.register('GtkAdjustment', exports)
