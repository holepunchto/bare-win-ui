const binding = require('../binding')
const { box, unbox } = require('./inspectable')
const ContentControl = require('./content-control')

module.exports = exports = class WinUIContentDialog extends ContentControl {
  _init() {
    return binding.contentDialogInit()
  }

  get title() {
    return unbox(binding.contentDialogTitle(this._tag))
  }

  set title(value) {
    binding.contentDialogTitle(this._tag, box(value, 'title'))
  }

  get primaryButtonText() {
    return binding.contentDialogPrimaryButtonText(this._tag)
  }

  set primaryButtonText(value) {
    binding.contentDialogPrimaryButtonText(this._tag, value)
  }

  get secondaryButtonText() {
    return binding.contentDialogSecondaryButtonText(this._tag)
  }

  set secondaryButtonText(value) {
    binding.contentDialogSecondaryButtonText(this._tag, value)
  }

  get closeButtonText() {
    return binding.contentDialogCloseButtonText(this._tag)
  }

  set closeButtonText(value) {
    binding.contentDialogCloseButtonText(this._tag, value)
  }

  get defaultButton() {
    return binding.contentDialogDefaultButton(this._tag)
  }

  set defaultButton(value) {
    binding.contentDialogDefaultButton(this._tag, value)
  }

  showAsync() {
    return binding.contentDialogShowAsync(this._tag)
  }

  hide() {
    binding.contentDialogHide(this._tag)

    return this
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: WinUIContentDialog }
    }
  }
}
