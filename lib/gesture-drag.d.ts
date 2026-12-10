import GTKGesture = require('./gesture')
import GTKGestureSingle = require('./gesture-single')

/** Reports drags, as a `GtkGestureDrag`. */
interface GTKGestureDrag extends GTKGestureSingle<GTKGestureDrag.Events> {
  /** Where the drag started, or `null` while no drag is under way. */
  getStartPoint(): { x: number; y: number } | null

  /** How far the drag has moved, or `null` while no drag is under way. */
  getOffset(): { x: number; y: number } | null
}

declare class GTKGestureDrag {
  constructor()
}

declare namespace GTKGestureDrag {
  export interface Events extends GTKGesture.Events {
    dragBegin: [startX: number, startY: number]
    dragUpdate: [offsetX: number, offsetY: number]
    dragEnd: [offsetX: number, offsetY: number]
  }
}

export = GTKGestureDrag
