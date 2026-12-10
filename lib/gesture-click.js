const binding = require('../binding')
const GTKGestureSingle = require('./gesture-single')
const wrap = require('./wrap')

module.exports = exports = class GTKGestureClick extends GTKGestureSingle {
  static _events = {
    ...GTKGestureSingle._events,
    pressed: binding.GESTURE_CLICK_EVENT_PRESSED,
    released: binding.GESTURE_CLICK_EVENT_RELEASED
  }

  _init() {
    return binding.gestureClickInit()
  }
}

wrap.register('GtkGestureClick', exports)
