// The mask follows the listeners and answers, so a signal is only connected
// while something listens or answers. Both hooks run while the listener is not
// in the list.
exports.added = function added(target, name) {
  const bit = bitOf(target, name)

  if (bit === undefined || target.listenerCount(name) !== 0) return

  update(target, target._mask | bit)
}

exports.removed = function removed(target, name) {
  const bit = bitOf(target, name)

  if (bit === undefined || target.listenerCount(name) !== 0) return

  update(target, target._mask & ~bit)
}

function bitOf(target, name) {
  const events = target.constructor._events

  return events === undefined ? undefined : events[name]
}

exports.answer = function answer(target, name, answers) {
  const bit = target.constructor._answers[name]

  if (bit === undefined) throw new TypeError(`${target.constructor.name} cannot answer ${name}`)

  update(target, answers ? target._mask | bit : target._mask & ~bit)
}

// GTK can report to an object with a listener or an answer at any time, so its
// wrapper is kept until it has neither. A window is kept by its class until it
// is destroyed instead, as GTK reports nothing more for it after that.
const observed = new Set()

function update(target, mask) {
  if (mask === target._mask) return

  target._eventMask(mask)

  target._mask = mask

  if (target.constructor._keptUntilDestroyed) return

  if (mask === 0) observed.delete(target)
  else observed.add(target)
}
