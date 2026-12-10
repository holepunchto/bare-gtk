import GBoxed = require('./boxed')

/** A description of a font, as a `PangoFontDescription`. */
interface PangoFontDescription extends GBoxed {
  /** A new description with the same fields, which changes independently. */
  copy(): PangoFontDescription

  /** The family list, such as `'Sans'`, or `null` if it is not set. */
  get family(): string | null
  set family(family: string)

  /** Set the size in device pixels, in Pango units, so the resolution does not scale it. */
  setAbsoluteSize(size: number): this
}

declare class PangoFontDescription {
  /** Create a description with no fields set. */
  constructor()
}

export = PangoFontDescription
