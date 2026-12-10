import GTKWidget = require('./widget')
import GTKTextBuffer = require('./text-buffer')

/** Several lines of editable text, as a `GtkTextView`. */
interface GTKTextView extends GTKWidget {
  /** The text the view shows. Set it to `null` for a new, empty buffer. */
  get buffer(): GTKTextBuffer
  set buffer(buffer: GTKTextBuffer | null)

  /** Whether the user can change the text. */
  editable: boolean

  /** How lines wrap, as a `WrapMode` value. */
  wrapMode: number

  /** What the text is for, as an `InputPurpose` value. */
  inputPurpose: number

  /** Hints for input methods, as `InputHints` values combined with `|`. */
  inputHints: number

  /** How lines line up with each other, as a `Justification` value. */
  justification: number
}

declare class GTKTextView {
  constructor()
}

export = GTKTextView
