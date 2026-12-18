var assert = require("assert");
var fs = require("fs");
var path = require("path");
var prefs = require("../src/pkjs/preferences");
var config = require("../src/pkjs/config");
var keys = require("../package.json").pebble.messageKeys;
var controls = config[1].items;
assert.deepStrictEqual(keys.slice(-2), ["BacklightColor", "BeepsEnabled"]);
assert.strictEqual(controls[0].messageKey, "BacklightColor");
assert.strictEqual(controls[1].messageKey, "BeepsEnabled");
assert.strictEqual(controls[0].defaultValue, "amber");
assert.strictEqual(controls[1].defaultValue, true);
assert.strictEqual(prefs.backlights.length, 5);
assert.strictEqual(new Set(prefs.backlights.map(function (b) { return b.id; })).size, 5);
assert.strictEqual(new Set(prefs.backlights.map(function (b) { return b.rgb; })).size, 5);
assert.deepStrictEqual(controls[0].options.map(function (o) { return o.value; }),
  prefs.backlights.map(function (b) { return b.id; }));

// Every option is forwarded as actual RGB888; both boolean states round-trip.
prefs.backlights.forEach(function (b) {
  assert(Number.isInteger(b.rgb) && b.rgb >= 0 && b.rgb <= 0xffffff);
  [true, false].forEach(function (enabled) {
    var parsed = prefs.parse({
      BacklightColor: { value: b.id },
      BeepsEnabled: { value: enabled },
    });
    assert.deepStrictEqual(parsed.message, {
      BacklightColor: b.rgb, BeepsEnabled: enabled ? 1 : 0,
    });
    assert.deepStrictEqual(parsed.settings, {
      BacklightColor: b.id, BeepsEnabled: enabled,
    });
  });
});
assert.deepStrictEqual(prefs.parse({}), { message: {}, settings: {} });
assert.deepStrictEqual(prefs.parse({ BeepsEnabled: { value: false } }).message, { BeepsEnabled: 0 });
assert.strictEqual(prefs.parse({ BacklightColor: { value: "invalid" } }), null);
assert.strictEqual(prefs.parse({ BeepsEnabled: { value: "false" } }), null);
assert.strictEqual(prefs.parse({ BeepsEnabled: null }), null);

var native = fs.readFileSync(path.join(__dirname, "../src/c/preferences_config.h"), "utf8");
assert.strictEqual(parseInt(native.match(/DEFAULT_BACKLIGHT_RGB\s+(0x[0-9a-f]+)/i)[1], 16),
  prefs.parse({ BacklightColor: { value: prefs.defaultBacklightId } }).message.BacklightColor);
assert.strictEqual(native.match(/DEFAULT_BEEPS_ENABLED\s+(true|false)/)[1] === "true", prefs.defaultBeepsEnabled);
console.log("All backlight options, beep states, defaults and partial/invalid messages passed.");
