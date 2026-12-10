import GObject = require('./object')

/** Cancels an async call, as a `GCancellable`. */
interface GCancellable extends GObject {
  /** Cancel the calls that were given this cancellable. */
  cancel(): this

  isCancelled(): boolean
}

declare class GCancellable {
  constructor()
}

export = GCancellable
