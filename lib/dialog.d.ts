import GTKWidget = require('./widget')
import GTKWindow = require('./window')

/** A dialog window, as a `GtkDialog`. */
interface GTKDialog<M extends Record<keyof M, unknown[]> = GTKDialog.Events> extends GTKWindow<M> {
  /**
   * Add a button that closes the dialog with `responseId`. Use 0 and up for your own buttons; the
   * negative values are the `ResponseType` values. Returns the button.
   */
  addButton(buttonText: string, responseId: number): GTKWidget

  /** Close the dialog with `responseId`, as if a button with that response was pressed. */
  response(responseId: number): this
}

declare class GTKDialog<M extends Record<keyof M, unknown[]> = GTKDialog.Events> {
  /** Create an empty dialog. */
  constructor()
}

declare namespace GTKDialog {
  export interface Events extends GTKWidget.Events {
    /** A button was pressed or the dialog was closed. */
    response: [responseId: number]
  }
}

export = GTKDialog
