import WinUIInputCursor = require('./input-cursor')

/** A system cursor, as an `InputSystemCursor`. */
interface WinUIInputSystemCursor extends WinUIInputCursor {
  /** An `InputSystemCursorShape` value. */
  readonly cursorShape: number
}

declare class WinUIInputSystemCursor {
  protected constructor()

  /** The system cursor of `shape`, an `InputSystemCursorShape` value. */
  static create(shape: number): WinUIInputSystemCursor | null
}

export = WinUIInputSystemCursor
