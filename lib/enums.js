const binding = require('../binding')

for (const [name, values] of Object.entries(binding.enums)) {
  exports[name] = Object.freeze(values)
}
