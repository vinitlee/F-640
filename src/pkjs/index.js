var Clay = require("@rebble/clay");
var config = require("./config");
var customClay = require("./custom-clay");
var themes = require("./presets");
var preview = require("./preview-mask.json");

// Manual handling lets the settings UI choose a phone-only preset ID while
// reusing the existing nine watch-side color keys and persisted Theme layout.
var clay = new Clay(config, customClay, {
  autoHandleEvents: false,
  userData: { themes: themes.presets, preview: preview },
});

Pebble.addEventListener("showConfiguration", function () {
  Pebble.openURL(clay.generateUrl());
});

Pebble.addEventListener("webviewclosed", function (event) {
  if (!event || !event.response) return; // Closing without Apply changes nothing.

  var selection;
  try {
    var response = event.response;
    var payload = JSON.parse(response.charAt(0) === "{" ? response : decodeURIComponent(response));
    selection = payload.ThemePreset && payload.ThemePreset.value;
  } catch (error) {
    console.log("F-640: invalid theme selection");
    return;
  }

  var preset = themes.find(selection);
  if (!preset) {
    console.log("F-640: unrecognized theme selection");
    return;
  }

  // Use Clay's message-key conversion, but send only the nine actual colors.
  // Save the phone-side selection only after the watch acknowledges the message.
  Pebble.sendAppMessage(Clay.prepareSettingsForAppMessage(themes.messageFor(preset)), function () {
    clay.setSettings("ThemePreset", preset.id);
    console.log("F-640: applied theme " + preset.id);
  }, function (error) {
    console.log("F-640: failed to apply theme: " + JSON.stringify(error));
  });
});
