const binding = require('../binding')
const GTKEventController = require('./event-controller')
const wrap = require('./wrap')

module.exports = exports = class GTKEventControllerMotion extends GTKEventController {
  static _events = {
    motion: binding.EVENT_CONTROLLER_MOTION_EVENT_MOTION,
    enter: binding.EVENT_CONTROLLER_MOTION_EVENT_ENTER,
    leave: binding.EVENT_CONTROLLER_MOTION_EVENT_LEAVE
  }

  _init() {
    return binding.eventControllerMotionInit()
  }
}

wrap.register('GtkEventControllerMotion', exports)
