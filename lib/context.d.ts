import GObject = require('./object')
import PangoFontDescription = require('./font-description')

/** What Pango lays out text with, as a `PangoContext`. */
interface PangoContext extends GObject {
  /** The default font of layouts made from the context. Reading it gives a copy. */
  fontDescription: PangoFontDescription
}

declare class PangoContext {
  constructor()
}

export = PangoContext
