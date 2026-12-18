var themes = require("./presets");
var preferences = require("./preferences");

function escapeHtml(value) {
  return String(value).replace(/[&<>"']/g, function (c) {
    return { "&": "&amp;", "<": "&lt;", ">": "&gt;", '"': "&quot;", "'": "&#39;" }[c];
  });
}

module.exports = [
  {
    type: "heading",
    defaultValue: "F-640",
  },
  {
    type: "section",
    items: [
      {
        type: "select",
        messageKey: "BacklightColor",
        label: "Backlight",
        defaultValue: preferences.defaultBacklightId,
        options: preferences.backlights.map(function (backlight) {
          return { value: backlight.id, label: backlight.name };
        }),
      },
      {
        type: "toggle",
        messageKey: "BeepsEnabled",
        label: "Beeps",
        defaultValue: preferences.defaultBeepsEnabled,
        description: "Play F-640's sound cues.",
      },
    ],
  },
  {
    type: "section",
    items: [
      {
        type: "radiogroup",
        id: "themes",
        messageKey: "ThemePreset", // Phone-only selection; index.js sends actual colors.
        label: "Choose a theme",
        defaultValue: themes.defaultId,
        options: themes.presets.map(function (preset) {
          return {
            value: preset.id,
            label: '<span class="f640-choice">' +
              '<canvas class="f640-preview" width="200" height="228" aria-hidden="true" data-preset="' +
              escapeHtml(preset.id) + '"></canvas>' +
              '<span class="f640-choice-text"><span class="f640-name">' + escapeHtml(preset.name) +
              '</span><span class="f640-description">' + escapeHtml(preset.description) +
              '</span></span></span>',
          };
        }),
      },
    ],
  },
  {
    type: "submit",
    defaultValue: "Apply settings",
  },
];
