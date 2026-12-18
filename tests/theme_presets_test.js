var assert = require("assert");
var themes = require("../src/pkjs/presets");
var fields = require("../src/pkjs/theme.json");
var mask = require("../src/pkjs/preview-mask.json");
var config = require("../src/pkjs/config");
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
  meta: { userData: { themes: themes.presets, preview: mask } },
  getItemById: function () { return { $element: [group] }; },
});
afterBuild();
assert.strictEqual(Object.keys(rendered).length, themes.presets.length);
themes.presets.forEach(function (preset) {
  var frame = rendered[preset.id], offset = 0;
  for (var i = 0; i < mask.runs.length; i += 2) {
    var role = mask.roles[mask.runs[i + 1]];
    var color = role === "Background" ? 0 : parseInt(preset.colors[role], 16);
    for (var n = 0; n < mask.runs[i]; n++) {
      assert.strictEqual(frame[offset++], (color >> 16) & 255);
      assert.strictEqual(frame[offset++], (color >> 8) & 255);
      assert.strictEqual(frame[offset++], color & 255);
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
