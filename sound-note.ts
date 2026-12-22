/**
 * Detect notes with the micro:bit V2 microphone
 */
//% color="#D83B7D" icon="\uf001" block="Sound Note"
namespace soundNote {
    const NAMES = ["C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"]

    // The real work happens in sound-note.cpp. This body only runs in the
    // simulator, which has no microphone data, so it always "hears" A4.
    //% shim=soundNote::listen
    function listen(): number {
        return 44000
    }

    // Piano key number, where A4 (440 Hz) is 69 and each semitone is 1
    function keyNumber(hz: number): number {
        return 69 + 12 * Math.log(hz / 440) / Math.log(2)
    }

    /**
     * Listens for about a tenth of a second and gives the frequency of the note
     * in hertz, or 0 if there is no clear note.
     */
    //% blockId=sound_note_frequency block="sound frequency (Hz)"
    //% weight=100
    export function frequency(): number {
        return listen() / 100
    }

    /**
     * Converts a frequency to the nearest note, such as "A4".
     * Gives an empty text if the frequency is 0.
     */
    //% blockId=sound_note_name block="note name of %hz Hz"
    //% hz.defl=440
    //% weight=90
    export function noteName(hz: number): string {
        if (hz <= 0)
            return ""
        const key = Math.round(keyNumber(hz))
        return NAMES[key % 12] + (Math.idiv(key, 12) - 1)
    }

    /**
     * Listens for about a tenth of a second and checks for one particular note.
     */
    //% blockId=sound_note_heard block="heard note %note"
    //% note.shadow="device_note"
    //% weight=80
    export function heard(note: number): boolean {
        const hz = frequency()
        return hz > 0 && Math.abs(keyNumber(hz) - keyNumber(note)) < 0.5
    }
}
