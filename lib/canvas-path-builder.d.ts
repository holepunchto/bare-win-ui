import { Wrapper } from 'bare-winrt-registry'
import WinUIObject = require('./object')

/** Builds a path out of lines and curves with Win2D, as a `CanvasPathBuilder`. Turn it into a `CanvasGeometry` to draw it. */
interface WinUICanvasPathBuilder extends WinUIObject {
  beginFigure(x: number, y: number): this

  addLine(x: number, y: number): this

  addCubicBezier(x1: number, y1: number, x2: number, y2: number, x: number, y: number): this

  /**
   * Add an elliptical arc to the point at `x` and `y`. `rotationAngle` is in radians, `sweepDirection` is a
   * `CanvasSweepDirection` value and `arcSize` is a `CanvasArcSize` value.
   */
  addArc(
    x: number,
    y: number,
    radiusX: number,
    radiusY: number,
    rotationAngle: number,
    sweepDirection: number,
    arcSize: number
  ): this

  /** Add an arc of the ellipse around the point at `x` and `y`. The angles are in radians. */
  addArc(
    x: number,
    y: number,
    radiusX: number,
    radiusY: number,
    startAngle: number,
    sweepAngle: number
  ): this

  /** End the figure, with `figureLoop` as a `CanvasFigureLoop` value. */
  endFigure(figureLoop: number): this
}

declare class WinUICanvasPathBuilder {
  /** A builder for the device `resourceCreator`, such as `CanvasDevice.getSharedDevice()`. */
  constructor(resourceCreator: Wrapper)
}

export = WinUICanvasPathBuilder
