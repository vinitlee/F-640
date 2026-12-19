// Backlight RGB888 is independent of the display's 64-color palette.
var backlights = [
  { id: "amber", name: "Amber (original)", rgb: 0xFF4400 },
  { id: "green", name: "F-91W green", rgb: 0x55FF00 },
  { id: "el-blue", name: "EL blue", rgb: 0x00BFFF },
  { id: "cool-white", name: "Cool white", rgb: 0xDDEEFF },
  { id: "red", name: "Red", rgb: 0xFF0000 },
];

function findBacklight(id) {
  for (var i = 0; i < backlights.length; i++) {
    if (backlights[i].id === id) return backlights[i];
  }
  return null;
}

// Separate the phone's stable option IDs from the native RGB888 value.
// Older configuration payloads may omit either preference.
function parse(payload) {
  var result = { message: {}, settings: {} };
  if (Object.prototype.hasOwnProperty.call(payload, "BacklightColor")) {
    var backlight = findBacklight(payload.BacklightColor && payload.BacklightColor.value);
    if (!backlight) return null;
    result.message.BacklightColor = backlight.rgb;
    result.settings.BacklightColor = backlight.id;
  }
  if (Object.prototype.hasOwnProperty.call(payload, "BeepsEnabled")) {
    var enabled = payload.BeepsEnabled && payload.BeepsEnabled.value;
    if (typeof enabled !== "boolean") return null;
    result.message.BeepsEnabled = enabled ? 1 : 0;
    result.settings.BeepsEnabled = enabled;
  }
  return result;
}

module.exports = {
  backlights: backlights,
  defaultBacklightId: "amber",
  defaultBeepsEnabled: true,
  parse: parse,
};
