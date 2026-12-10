import GObject = require('./object')
import GDKDevice = require('./device')

/** The base of the objects that report input on a widget, as a `GtkEventController`. */
interface GTKEventController<M extends Record<keyof M, unknown[]> = {}> extends GObject<M> {
  /** When the controller sees an event, as a `PropagationPhase` value. */
  propagationPhase: number

  /** The device of the event being handled, or `null` outside an event. */
  getCurrentEventDevice(): GDKDevice | null

  /** Forget the input in progress. A gesture reports `cancel` for each sequence it was tracking. */
  reset(): this
}

declare class GTKEventController<M extends Record<keyof M, unknown[]> = {}> {
  protected constructor()
}

export = GTKEventController
