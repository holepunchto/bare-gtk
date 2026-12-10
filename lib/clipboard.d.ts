import GObject = require('./object')
import GCancellable = require('./cancellable')
import GDKContentFormats = require('./content-formats')

/** A clipboard, as a `GdkClipboard`. Get one from a `GDKDisplay`. */
interface GDKClipboard extends GObject {
  /**
   * Read the text on the clipboard, or `null` if there is none. The promise rejects with an error
   * that has the `code` and `domain` of the `GError`, such as when `cancellable` is cancelled.
   */
  readTextAsync(cancellable: GCancellable | null): Promise<string | null>

  /** Put `text` on the clipboard. */
  setText(text: string): this

  /** The formats of what the clipboard holds. */
  readonly formats: GDKContentFormats
}

declare class GDKClipboard {
  protected constructor()
}

export = GDKClipboard
