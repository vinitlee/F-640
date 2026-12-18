module.exports = function () {
  // This function is serialized into Clay's separate settings WebView. Everything
  // it needs is either defined here or passed in via meta.userData.
  var clay = this;

  clay.on(clay.EVENTS.AFTER_BUILD, function () {
    var data = clay.meta.userData;
    var mask = data.preview;
    var themes = data.themes;
    var group = clay.getItemById("themes").$element[0];

    var style = document.createElement("style");
    style.textContent = [
      "html,body{background:#101214;color:#f3f3f2;font-family:-apple-system,BlinkMacSystemFont,system-ui,sans-serif;}",
      "body{max-width:540px;margin:0 auto;padding:12px 16px 24px;box-sizing:border-box;}",
      ".component-heading{padding:12px 0 14px;}",
      ".component-heading h1{font-size:26px;letter-spacing:.04em;margin:0;}",
      ".section{background:none;box-shadow:none;border-radius:0;}",
      ".section>.component.component-select,.section>.component.component-toggle{background:#1c2024;border:1px solid #363a3f;border-radius:12px;margin:0 0 9px;padding:0;color:#f3f3f2;}",
      ".component-select label,.component-toggle label{padding:14px 12px;min-height:48px;box-sizing:border-box;}",
      ".component-select .value{color:#f2b56a;}",
      ".component-select .value:after{border-top-color:#f2b56a;}",
      ".component-toggle .description{padding:0 12px 12px;color:#b9bfc4;}",
      ".component-toggle input:checked+.graphic .slide{background:#765b3b;}",
      ".component-toggle input:checked+.graphic .marker{background:#f2b56a;}",
      ".section>.component.component-radio{padding:0;margin:0;}",
      ".component-radio>.label{font-size:14px;font-weight:600;color:#b7bdc1;padding:0 0 10px 2px;}",
      ".component-radio .radio-group{padding:0;}",
      ".component-radio .radio-group>label{background:#1c2024;border:1px solid #363a3f;border-radius:12px;padding:10px;margin:0 0 9px;min-height:110px;box-sizing:border-box;position:relative;cursor:pointer;}",
      ".component-radio .radio-group>label.f640-selected{background:#263034;border:2px solid #f2b56a;padding:9px;}",
      ".component-radio .radio-group>label>span.label{flex:1;min-width:0;}",
      ".f640-choice{display:flex;align-items:center;min-width:0;}",
      ".f640-preview{display:block;width:96px;height:auto;image-rendering:pixelated;border-radius:8px;flex-shrink:0;background:#000;margin-right:12px;}",
      ".f640-choice-text{display:block;min-width:0;}",
      ".f640-name{display:block;font-size:16px;font-weight:650;line-height:1.2;color:#f3f3f2;margin-bottom:5px;}",
      ".f640-description{display:block;font-size:12px;line-height:1.35;color:#b9bfc4;}",
      ".component-radio .radio-group i{margin-left:12px;width:18px;height:18px;border:2px solid #777e84;}",
      ".component-radio .radio-group input:checked+i{border-color:#f2b56a;}",
      ".component-radio .radio-group input:checked+i:after{background:#f2b56a;}",
      ".component-radio .radio-group input:focus+i{outline:2px solid #fff;outline-offset:3px;}",
      ".component-submit{position:sticky;bottom:0;padding:12px 0 8px;background:#101214;z-index:5;}",
      ".component-submit button{background:#f2b56a;color:#161410;border:0;border-radius:9px;width:100%;min-height:46px;font-size:16px;font-weight:700;box-shadow:none;}",
      "@media(max-width:350px){body{padding:8px 10px 18px;}.f640-preview{width:78px;margin-right:9px;}.f640-name{font-size:14px;}.component-radio .radio-group i{margin-left:6px;}}",
    ].join("\n");
    document.head.appendChild(style);

    function themeFor(id) {
      for (var i = 0; i < themes.length; i++) {
        if (themes[i].id === id) return themes[i];
      }
      return null;
    }

    function pixelColor(value) {
      var hex = parseInt(value, 16);
      return [(hex >> 16) & 255, (hex >> 8) & 255, hex & 255];
    }

    function renderPreview(canvas) {
      var theme = themeFor(canvas.getAttribute("data-preset"));
      if (!theme) return;
      var ctx = canvas.getContext("2d");
      if (!ctx) return;
      var frame = ctx.createImageData(mask.width, mask.height);
      var lookup = mask.roles.map(function (role) {
        return pixelColor(role === "Background" ? "0x000000" : theme.colors[role]);
      });
      var cursor = 0;
      for (var i = 0; i < mask.runs.length; i += 2) {
        var count = mask.runs[i];
        var color = lookup[mask.runs[i + 1]];
        for (var n = 0; n < count; n++) {
          frame.data[cursor++] = color[0];
          frame.data[cursor++] = color[1];
          frame.data[cursor++] = color[2];
          frame.data[cursor++] = 255;
        }
      }
      ctx.putImageData(frame, 0, 0);
    }

    Array.prototype.forEach.call(group.querySelectorAll("canvas.f640-preview"), renderPreview);

    function highlightSelection() {
      Array.prototype.forEach.call(group.querySelectorAll(".radio-group > label"), function (label) {
        label.classList.toggle("f640-selected", label.querySelector("input").checked);
      });
    }
    group.addEventListener("change", highlightSelection);
    highlightSelection();
  });
};
