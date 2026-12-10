// The mask follows the listeners and answers, so a signal is only connected
// while something listens or answers.
module.exports = exports = function observe(target) {
  target._mask = 0

  const events = target.constructor._events

  if (events === undefined) return

  target._observers = {
    newListener(name) {
      const bit = events[name]

      if (bit === undefined || target.listenerCount(name) !== 0) return

      update(target, target._mask | bit)
    },
    removeListener(name) {
      const bit = events[name]

      if (bit === undefined || target.listenerCount(name) !== 0) return

      update(target, target._mask & ~bit)
    }
  }

  exports.resume(target)
}

// Put back the observers that `removeAllListeners()` took away.
exports.resume = function resume(target) {
  const observers = target._observers

  if (observers === undefined) return

  for (const [name, observer] of Object.entries(observers)) {
    if (!target.listeners(name).includes(observer)) target.on(name, observer)
  }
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
