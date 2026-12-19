var Clay = require("@rebble/clay");
var config = require("./config");
var customClay = require("./custom-clay");
var themes = require("./presets");
var preferences = require("./preferences");
var preview = require("./preview-mask.json");
var displayPreview = require("./display-preview");

// Manual handling lets the UI choose stable IDs while sending actual RGB
// values and preferences to the watch.
var clay = new Clay(config, customClay, {
  autoHandleEvents: false,
  userData: { themes: themes.presets, preview: preview, displayPalette: displayPreview.palette },
});

Pebble.addEventListener("showConfiguration", function () {
  Pebble.openURL(clay.generateUrl());
});

Pebble.addEventListener("webviewclosed", function (event) {
  if (!event || !event.response) return; // Closing without Apply changes nothing.

  var preset, prefs;
  try {
    var response = event.response;
    var payload = JSON.parse(response.charAt(0) === "{" ? response : decodeURIComponent(response));
    preset = themes.find(payload.ThemePreset && payload.ThemePreset.value);
    prefs = preferences.parse(payload);
  } catch (error) {
    console.log("F-640: invalid settings");
    return;
  }

  if (!preset || !prefs) {
    console.log("F-640: unrecognized settings");
    return;
  }

  var message = themes.messageFor(preset);
  Object.keys(prefs.message).forEach(function (key) {
    message[key] = prefs.message[key];
  });
  var settings = prefs.settings;
  settings.ThemePreset = preset.id;

  // Save the phone-side selections only after the watch acknowledges them.
  Pebble.sendAppMessage(Clay.prepareSettingsForAppMessage(message), function () {
    clay.setSettings(settings);
    console.log("F-640: applied settings");
  }, function (error) {
    console.log("F-640: failed to apply settings: " + JSON.stringify(error));
  });
});
