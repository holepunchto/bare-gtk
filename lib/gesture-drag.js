const binding = require('../binding')
const GTKGestureSingle = require('./gesture-single')
const wrap = require('./wrap')

module.exports = exports = class GTKGestureDrag extends GTKGestureSingle {
  static _events = {
    ...GTKGestureSingle._events,
    dragBegin: binding.GESTURE_DRAG_EVENT_DRAG_BEGIN,
    dragUpdate: binding.GESTURE_DRAG_EVENT_DRAG_UPDATE,
    dragEnd: binding.GESTURE_DRAG_EVENT_DRAG_END
  }

  _init() {
    return binding.gestureDragInit()
  }

  getStartPoint() {
    return binding.gestureDragGetStartPoint(this._tag)
  }

  getOffset() {
    return binding.gestureDragGetOffset(this._tag)
  }
}

wrap.register('GtkGestureDrag', exports)
