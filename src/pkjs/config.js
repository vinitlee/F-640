var theme = require("./theme.json");

module.exports = [
  {
    type: "heading",
    defaultValue: "F-640",
  },
  {
    type: "text",
    defaultValue: "Watchface styling configuration",
  },
  {
    type: "section",
    items: [
      { type: "heading", defaultValue: "Colors" }
    ].concat(theme.map(function (color) {
      return {
        type: "color",
        messageKey: color.messageKey,
        defaultValue: color.defaultValue,
        label: color.label,
      };
    })),
  },
  {
    type: "submit",
    defaultValue: "Save Settings",
  },
];
