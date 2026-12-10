const binding = require('../binding')
const GTKLayoutChild = require('./layout-child')
const wrap = require('./wrap')

module.exports = exports = class BareFrameLayoutChild extends GTKLayoutChild {
  get frame() {
    return binding.frameLayoutChildFrame(this._tag)
  }

  set frame({ x, y, width, height }) {
    binding.frameLayoutChildFrame(this._tag, x, y, width, height)
  }

  get transform() {
    return binding.frameLayoutChildTransform(this._tag)
  }

  set transform(value) {
    binding.frameLayoutChildTransform(this._tag, value)
  }
}

wrap.register('BareFrameLayoutChild', exports)
