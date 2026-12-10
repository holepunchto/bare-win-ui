import { Wrapper } from 'bare-winrt-registry'

/**
 * Return the tag of `object` in this addon, adopting it from another addon first if needed.
 * @throws A `TypeError`, naming `name`, when `object` is neither a wrapper nor `null`.
 */
export function adopt(object: Wrapper, name: string): number
export function adopt(object: null, name: string): null
