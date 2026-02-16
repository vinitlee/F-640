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
      {
        type: "heading",
        defaultValue: "Colors",
      },
      {
        type: "color",
        messageKey: "DialColor",
        defaultValue: "0x000000",
        label: "Dial",
      },
      {
        type: "color",
        messageKey: "DigitsColor",
        defaultValue: "0x000000",
        label: "Digits",
      },
      {
        type: "color",
        messageKey: "ScreenColor",
        defaultValue: "0xFFFFAA",
        label: "Screen",
      },
      {
        type: "color",
        messageKey: "ShadowColor",
        defaultValue: "0xFFAA55",
        label: "Shadow",
      },
      {
        type: "color",
        messageKey: "OuterBezelColor",
        defaultValue: "0x0000FF",
        label: "Outer Bezel",
      },
      {
        type: "color",
        messageKey: "TitleColor",
        defaultValue: "0xFFFFFF",
        label: "Title",
      },
      {
        type: "color",
        messageKey: "LinesColor",
        defaultValue: "0xAAAAAA",
        label: "Lines",
      },
      {
        type: "color",
        messageKey: "DecalsColor",
        defaultValue: "0xAAAA55",
        label: "Decals",
      },
      {
        type: "color",
        messageKey: "MiniButtonsColor",
        defaultValue: "0xAA0000",
        label: "Mini Buttons",
      },
    ],
  },
  {
    type: "submit",
    defaultValue: "Save Settings",
  },
];
