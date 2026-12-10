const binding = require('../binding')
const GBoxed = require('./boxed')

module.exports = exports = class GDKContentFormats extends GBoxed {
  // A wrapper of existing formats is made from their tag alone.
  constructor(mimeTypes) {
    super(mimeTypes === null || Array.isArray(mimeTypes) ? { mimeTypes } : mimeTypes)
  }

  _init({ mimeTypes }) {
    return binding.contentFormatsNew(mimeTypes)
  }

  getMimeTypes() {
    return binding.contentFormatsGetMimeTypes(this._tag)
  }

  containMimeType(mimeType) {
    return binding.contentFormatsContainMimeType(this._tag, mimeType)
  }
}
