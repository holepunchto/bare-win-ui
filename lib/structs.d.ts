import { Wrapper } from 'bare-winrt-registry'
import WinUIObject = require('./object')

export interface Point {
  x: number
  y: number
}

export interface Size {
  width: number
  height: number
}

export interface Rect {
  x: number
  y: number
  width: number
  height: number
}

/** A `PointInt32`, in physical pixels. */
export interface PointInt32 {
  x: number
  y: number
}

/** A `SizeInt32`, in physical pixels. */
export interface SizeInt32 {
  width: number
  height: number
}

/** A `RectInt32`, in physical pixels. */
export interface RectInt32 {
  x: number
  y: number
  width: number
  height: number
}

export interface Vector2 {
  x: number
  y: number
}

export interface Vector3 {
  x: number
  y: number
  z: number
}

/** Components from 0 to 255. */
export interface Color {
  a: number
  r: number
  g: number
  b: number
}

export interface Thickness {
  left: number
  top: number
  right: number
  bottom: number
}

export interface CornerRadius {
  topLeft: number
  topRight: number
  bottomRight: number
  bottomLeft: number
}

export interface Matrix4x4 {
  m11: number
  m12: number
  m13: number
  m14: number
  m21: number
  m22: number
  m23: number
  m24: number
  m31: number
  m32: number
  m33: number
  m34: number
  m41: number
  m42: number
  m43: number
  m44: number
}

/** A weight from 1 to 999, such as 400 for normal and 700 for bold. */
export interface FontWeight {
  weight: number
}

export interface DeploymentProgress {
  /** A `DeploymentProgressState` value. */
  state: number

  /** From 0 to 100. */
  percentage: number
}

/** A value that WinRT types as `Object`, as it is read. */
export type Inspectable = string | number | boolean | WinUIObject | null

/** A value that WinRT types as `Object`, as it is written. */
export type InspectableInput = string | number | boolean | Wrapper | null
