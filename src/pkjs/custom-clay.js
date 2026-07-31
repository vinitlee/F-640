module.exports = function (minified) {
    var clayConfig = this;

    // function updateWatchConfig() {
    //     var dict = clay.getSettings(e.response);
    //     Pebble.sendAppMessage(dict, function (e) {
    //         console.log('Sent config data to Pebble');
    //     }, function (e) {
    //         console.log('Failed to send config data!');
    //         console.log(JSON.stringify(e));
    //     });
    // }

    clayConfig.on(clayConfig.EVENTS.AFTER_BUILD, function () {
        // var dial = clayConfig.getItemByMessageKey('DialColor')
        // dial.on('change', function () {
        //     updateWatchConfig();
        // });

        clayConfig.getItemByType("text").forEach(function (item) {
            item.set("Boop");
        });
    });
};