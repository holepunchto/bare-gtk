const binding = require('../binding')
const GTKEventController = require('./event-controller')
const GDKEventSequence = require('./event-sequence')
const wrap = require('./wrap')

module.exports = exports = class GTKGesture extends GTKEventController {
  static _events = {
    cancel: binding.GESTURE_EVENT_CANCEL
  }

  setState(state) {
    return binding.gestureSetState(this._tag, state)
  }

  _oncancel(sequence) {
    this.emit('cancel', wrap(GDKEventSequence, sequence))
  }
}

wrap.register('GtkGesture', exports)
