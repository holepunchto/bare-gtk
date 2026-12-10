import GTKDialog = require('./dialog')
import GTKWindow = require('./window')

/** A dialog that shows a message, as a `GtkMessageDialog`. */
interface GTKMessageDialog extends GTKDialog {
  /** The main message. */
  text: string | null

  /** Text shown below the main message. */
  secondaryText: string | null
}

declare class GTKMessageDialog {
  /**
   * Create a message dialog. `flags` are `DialogFlags` values combined with `|`, `type` is a
   * `MessageType` value and `buttons` is a `ButtonsType` value. `message` is shown as it is, never
   * as a format.
   */
  constructor(
    parent: GTKWindow | null,
    flags: number,
    type: number,
    buttons: number,
    message: string | null
  )
}

export = GTKMessageDialog
