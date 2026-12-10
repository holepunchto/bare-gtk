const binding = require('../binding')
const GBoxed = require('./boxed')

const classes = new Map()

module.exports = exports = function wrap(Class, tag) {
  if (tag === null) return null

  return binding.wrapper(tag) || new (specific(Class, tag))({ tag })
}

// Modules that bind libraries built on GTK, such as WebKitGTK, register their
// classes here too.
exports.register = function register(type, Class) {
  classes.set(type, Class)
}

// An object is wrapped as the class of the nearest of its types that is bound,
// unless that is not a `Class`.
function specific(Class, tag) {
  if (Class.prototype instanceof GBoxed) return Class

  // Required here, as every class requires this module, so that every class of
  // this module is registered even if only some were required.
  require('../index')

  for (const type of binding.objectTypeNames(tag)) {
    const Specific = classes.get(type)

    if (Specific !== undefined) return Specific.prototype instanceof Class ? Specific : Class
  }

  return Class
}
