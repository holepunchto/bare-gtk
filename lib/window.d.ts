import GTKWidget = require('./widget')
import GDKSurface = require('./surface')

/**
 * A top level window, as a `GtkWindow`. GTK keeps a window until it is destroyed, and so does its
 * wrapper, with its listeners and answers.
 */
interface GTKWindow<M extends Record<keyof M, unknown[]> = GTKWidget.Events> extends GTKWidget<M> {
  /** The surface the window draws on, or `null` before it is shown. */
  getSurface(): GDKSurface | null

  /**
   * Where the window is drawn within its surface. Client side decorations, such as a shadow, take
   * up the rest.
   */
  getSurfaceTransform(): { x: number; y: number }

  /** The widget that has the focus in the window, or `null` to take the focus away. */
  focusWidget: GTKWidget | null

  /**
   * The answer to `close-request`, `true` to keep the window open. `null` leaves the signal
   * unconnected, so the window closes. An answer that throws or returns a value that is not a
   * boolean is reported as an uncaught exception, and the window closes.
   */
  closeRequest: (() => boolean) | null

  /** Ask the window to close, as the user would. `closeRequest` is asked first. */
  close(): this

  /** Destroy the window. */
  destroy(): this

  /** Show the window and ask for it to be raised and given the keyboard focus. */
  present(): this

  /** Whether the window has the keyboard focus of the windowing system. */
  readonly isActive: boolean

  title: string | null

  /** The width the window opens at. */
  defaultWidth: number

  /** The height the window opens at. */
  defaultHeight: number

  /** The one widget the window holds, or `null`. */
  child: GTKWidget | null
}

declare class GTKWindow<M extends Record<keyof M, unknown[]> = GTKWidget.Events> {
  /**
   * Create a hidden window. Set `visible` to show it, and add it to the application with
   * `addWindow()`.
   */
  constructor()
}

export = GTKWindow
