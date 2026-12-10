const binding = require('../binding')
const GObject = require('./object')
const wrap = require('./wrap')

module.exports = exports = class GDKFrameClock extends GObject {
  static _events = {
    afterPaint: binding.FRAME_CLOCK_EVENT_AFTER_PAINT,
    update: binding.FRAME_CLOCK_EVENT_UPDATE
  }

  getFrameCounter() {
    return binding.frameClockGetFrameCounter(this._tag)
  }

  getFrameTime() {
    return binding.frameClockGetFrameTime(this._tag)
  }

  beginUpdating() {
    binding.frameClockBeginUpdating(this._tag)
    return this
  }

  endUpdating() {
    binding.frameClockEndUpdating(this._tag)
    return this
  }
}

wrap.register('GdkFrameClock', exports)
