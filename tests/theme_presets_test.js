var assert = require("assert");
var themes = require("../src/pkjs/presets");
var fields = require("../src/pkjs/theme.json");
var mask = require("../src/pkjs/preview-mask.json");
var config = require("../src/pkjs/config");
var displayPreview = require("../src/pkjs/display-preview");
var calibration = require("../src/pkjs/display-calibration.json");
var keys = fields.map(function (field) { return field.messageKey; });
assert.deepStrictEqual(require("../package.json").pebble.messageKeys.slice(0, keys.length), keys);
var ids = {};

assert.strictEqual(themes.defaultId, "original");
fields.forEach(function (field) {
  assert.strictEqual(themes.find("original").colors[field.messageKey], field.defaultValue);
});
themes.presets.forEach(function (preset) {
  assert(!ids[preset.id]);
  ids[preset.id] = true;
  var message = themes.messageFor(preset);
  assert.deepStrictEqual(Object.keys(message), keys);
  Object.keys(message).forEach(function (key) {
    var color = message[key];
    assert(Number.isInteger(color) && color >= 0 && color <= 0xffffff);
    [0, 8, 16].forEach(function (shift) {
      assert.strictEqual(((color >> shift) & 255) % 85, 0);
    });
  });
});
var options = config[2].items[0].options;
assert.deepStrictEqual(options.map(function (option) { return option.value; }),
  themes.presets.map(function (preset) { return preset.id; }));
var count = 0;
for (var i = 0; i < mask.runs.length; i += 2) {
  assert(mask.runs[i] > 0);
  assert(mask.runs[i + 1] >= 0 && mask.runs[i + 1] < mask.roles.length);
  count += mask.runs[i];
}
assert.strictEqual(count, mask.width * mask.height);
console.log("Theme presets and preview mask passed.");

// Exercise the WebView hook without a phone browser. A canvas mock validates
// that all pixels receive the expected theme role and that selection highlights.
var rendered = {}, labels = [], canvases = [], selected = themes.defaultId;
themes.presets.forEach(function (preset) {
  canvases.push({
    getAttribute: function () { return preset.id; },
    getContext: function () { return {
      createImageData: function (width, height) {
        return { data: new Uint8ClampedArray(width * height * 4) };
      },
      putImageData: function (frame) { rendered[preset.id] = frame.data; },
    }; },
  });
  labels.push({
    highlighted: false,
    querySelector: function () { return { checked: selected === preset.id }; },
    classList: { toggle: function (name, force) {
      labels[themes.presets.indexOf(preset)].highlighted = force;
    } },
  });
});
var change, afterBuild;
var group = {
  querySelectorAll: function (query) { return query.indexOf("canvas") === 0 ? canvases : labels; },
  addEventListener: function (event, callback) { if (event === "change") change = callback; },
};
global.document = {
  createElement: function () { return {}; },
  head: { appendChild: function () {} },
};
require("../src/pkjs/custom-clay").call({
  EVENTS: { AFTER_BUILD: "after" },
  on: function (event, callback) { afterBuild = callback; },
  meta: { userData: { themes: themes.presets, preview: mask, displayPalette: displayPreview.palette } },
  getItemById: function () { return { $element: [group] }; },
});
afterBuild();
assert.strictEqual(Object.keys(rendered).length, themes.presets.length);
themes.presets.forEach(function (preset) {
  var frame = rendered[preset.id], offset = 0;
  for (var i = 0; i < mask.runs.length; i += 2) {
    var role = mask.roles[mask.runs[i + 1]];
    var color = displayPreview.palette[role === "Background" ? 0 : parseInt(preset.colors[role], 16)];
    for (var n = 0; n < mask.runs[i]; n++) {
      assert.strictEqual(frame[offset++], color[0]);
      assert.strictEqual(frame[offset++], color[1]);
      assert.strictEqual(frame[offset++], color[2]);
      assert.strictEqual(frame[offset++], 255);
    }
  }
});
assert(labels[0].highlighted);
selected = "negative";
change();
assert(!labels[0].highlighted);
assert(labels[themes.presets.length - 1].highlighted);
delete global.document;
console.log("All preview pixels and selection highlighting passed the WebView mock.");

// Native RGB222 stays unchanged; calibrated RGB is used only by the thumbnails.
assert.strictEqual(calibration.lab.length, 64);
assert.strictEqual(Object.keys(displayPreview.palette).length, 64);
function approxRgb(actual, expected) {
  actual.forEach(function (c, i) { assert(Math.abs(c - expected[i]) <= 1); });
}
approxRgb(displayPreview.labToRgb(calibration.lab[0], 1), [75, 81, 84]);
approxRgb(displayPreview.labToRgb(calibration.lab[1], 1), [85, 97, 116]);
approxRgb(displayPreview.labToRgb(calibration.lab[63], 1), [164, 171, 165]);
calibration.lab.forEach(function (lab, index) {
  assert.strictEqual(lab.length, 3);
  lab.forEach(function (c) { assert(Number.isFinite(c)); });
  var native = displayPreview.nativeRgbForIndex(index);
  [0, 8, 16].forEach(function (shift) { assert(((native >> shift) & 255) % 85 === 0); });
  assert.deepStrictEqual(displayPreview.palette[native],
    displayPreview.labToRgb(lab, calibration.previewContrast));
  displayPreview.palette[native].forEach(function (c) { assert(Number.isInteger(c) && c >= 0 && c <= 255); });
});
assert.strictEqual(displayPreview.nativeRgbForIndex(63), 0xffffff);
assert.strictEqual(displayPreview.nativeRgbForIndex(1), 0x000055);
function labFor(color) {
  var hex = parseInt(color, 16);
  var index = ((hex >> 16) & 255) / 85 * 16 + ((hex >> 8) & 255) / 85 * 4 + (hex & 255) / 85;
  return calibration.lab[index];
}
themes.presets.forEach(function (preset) {
  var bg = labFor(preset.colors.ScreenColor);
  var shadow = labFor(preset.colors.ShadowColor);
  var digit = labFor(preset.colors.DigitsColor);
  var gap = Math.abs(bg[0] - shadow[0]);
  assert(gap >= 3.5 && gap <= 6, preset.id + ": inactive contrast");
  assert(Math.abs(bg[0] - digit[0]) >= 25, preset.id + ": active contrast");
  assert(Math.hypot(bg[1] - shadow[1], bg[2] - shadow[2]) <= 4.5, preset.id + ": chromatic match");
  assert((bg[0] - shadow[0]) * (bg[0] - digit[0]) > 0, preset.id + ": polarity");
});
console.log("64 measured colors, Lab conversion, and LCD contrast targets passed.");
