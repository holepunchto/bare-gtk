const binding = require('../binding')
const GObject = require('./object')
const wrap = require('./wrap')
const GDKDevice = require('./device')

module.exports = exports = class GTKEventController extends GObject {
  get propagationPhase() {
    return binding.eventControllerPropagationPhase(this._tag)
  }

  set propagationPhase(phase) {
    binding.eventControllerPropagationPhase(this._tag, phase)
  }

  getCurrentEventDevice() {
    return wrap(GDKDevice, binding.eventControllerGetCurrentEventDevice(this._tag))
  }

  reset() {
    binding.eventControllerReset(this._tag)
    return this
  }
}

wrap.register('GtkEventController', exports)
