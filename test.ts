basic.forever(function () {
    const hz = soundNote.frequency()
    if (hz > 0) {
        serial.writeLine(soundNote.noteName(hz) + " " + hz)
        basic.showString(soundNote.noteName(hz))
    } else {
        basic.clearScreen()
    }
})
