var fields = require("./theme.json");
var definitions = require("./theme-presets.json");

var presets = definitions.map(function (definition) {
  var colors = {};
  fields.forEach(function (field) {
    var key = field.messageKey;
    colors[key] = Object.prototype.hasOwnProperty.call(definition.colors, key)
      ? definition.colors[key]
      : field.defaultValue;
  });
  return {
    id: definition.id,
    name: definition.name,
    description: definition.description,
    colors: colors,
  };
});

function find(id) {
  for (var i = 0; i < presets.length; i++) {
    if (presets[i].id === id) return presets[i];
  }
  return null;
}

function messageFor(preset) {
  var message = {};
  fields.forEach(function (field) {
    message[field.messageKey] = parseInt(preset.colors[field.messageKey], 16);
  });
  return message;
}

module.exports = {
  presets: presets,
  defaultId: presets[0].id,
  find: find,
  messageFor: messageFor,
};
