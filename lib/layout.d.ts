import GObject = require('./object')
import PangoContext = require('./context')
import PangoFontDescription = require('./font-description')

/** A paragraph of text laid out in lines, as a `PangoLayout`. */
interface PangoLayout extends GObject {
  text: string

  /** Lay out Pango markup, such as `'<b>bold</b>'`. */
  setMarkup(markup: string): this

  /** How lines wrap, as a `PangoWrapMode` value. */
  wrap: number

  /** The width to wrap at, in Pango units, or -1 for no limit. */
  width: number

  /**
   * The font of the layout, or `null` for the font of its context. Reading it gives a copy.
   */
  fontDescription: PangoFontDescription | null

  /** The size of the laid out text, in pixels. */
  getPixelSize(): { width: number; height: number }

  getLineCount(): number
}

declare class PangoLayout {
  constructor(context: PangoContext)
}

export = PangoLayout
