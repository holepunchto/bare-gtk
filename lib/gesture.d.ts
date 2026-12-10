import GTKEventController = require('./event-controller')
import GDKEventSequence = require('./event-sequence')

/** The base of the controllers that recognise gestures, as a `GtkGesture`. */
interface GTKGesture<
  M extends Record<keyof M, unknown[]> = GTKGesture.Events
> extends GTKEventController<M> {
  /** Claim or deny the current event sequence, as an `EventSequenceState` value. */
  setState(state: number): boolean
}

declare class GTKGesture<M extends Record<keyof M, unknown[]> = GTKGesture.Events> {
  protected constructor()
}

declare namespace GTKGesture {
  export interface Events {
    /**
     * The gesture was cancelled for `sequence`, such as by another gesture claiming its events.
     * `sequence` is `null` for the events of a pointer.
     */
    cancel: [sequence: GDKEventSequence | null]
  }
}

export = GTKGesture
