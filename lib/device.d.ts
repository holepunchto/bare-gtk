import GObject = require('./object')

/** An input device, as a `GdkDevice`. */
interface GDKDevice extends GObject {
  /** What kind of device it is, as an `InputSource` value. */
  readonly source: number
}

declare class GDKDevice {
  protected constructor()
}

export = GDKDevice
