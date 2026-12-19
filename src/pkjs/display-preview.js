// Read measured CIELAB, not nominal screen RGB or the camera's BGR output.
var calibration = require("./display-calibration.json");

// CIELAB (D65 assumed) -> XYZ -> standard sRGB. These are estimates for the
// phone preview, not colors that can be sent to the Pebble's RGB222 display.
function labToRgb(lab, contrast) {
  var l = calibration.previewPivotL + (lab[0] - calibration.previewPivotL) * contrast;
  l = Math.max(0, Math.min(100, l));
  var fy = (l + 16) / 116;
  var fx = fy + lab[1] / 500;
  var fz = fy - lab[2] / 200;
  function inverse(t) {
    return t > 6 / 29 ? t * t * t : (116 * t - 16) / (24389 / 27);
  }
  var x = 0.95047 * inverse(fx);
  var y = inverse(fy);
  var z = 1.08883 * inverse(fz);
  function channel(c) {
    var srgb = c <= 0.0031308 ? 12.92 * c : 1.055 * Math.pow(c, 1 / 2.4) - 0.055;
    return Math.round(255 * Math.max(0, Math.min(1, srgb)));
  }
  return [
    channel( 3.2404542 * x - 1.5371385 * y - 0.4985314 * z),
    channel(-0.9692660 * x + 1.8760108 * y + 0.0415560 * z),
    channel( 0.0556434 * x - 0.2040259 * y + 1.0572252 * z),
  ];
}

function nativeRgbForIndex(index) {
  return (((index >> 4) & 3) * 85 << 16) |
         (((index >> 2) & 3) * 85 << 8) |
         ((index & 3) * 85);
}

// A numeric RGB888-keyed lookup for the serialized Clay WebView hook.
var palette = {};
calibration.lab.forEach(function (lab, index) {
  palette[nativeRgbForIndex(index)] = labToRgb(lab, calibration.previewContrast);
});

module.exports = {
  labToRgb: labToRgb,
  nativeRgbForIndex: nativeRgbForIndex,
  palette: palette,
};
