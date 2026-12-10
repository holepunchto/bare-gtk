import GBoxed = require('./boxed')

/** The formats that content is available in, as a `GdkContentFormats`. */
interface GDKContentFormats extends GBoxed {
  /** The mime types of the formats. */
  getMimeTypes(): string[]

  /** Whether `mimeType` is one of the formats. */
  containMimeType(mimeType: string): boolean
}

declare class GDKContentFormats {
  constructor(mimeTypes: string[] | null)
}

export = GDKContentFormats
