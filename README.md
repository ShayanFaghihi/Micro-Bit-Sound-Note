# Sound Note

A MakeCode extension that detects notes with the built-in microphone of the **micro:bit V2**.
It adds three blocks:

| Block | Gives |
| --- | --- |
| `sound frequency (Hz)` | the frequency of the note being played, or 0 if there is no clear note |
| `note name of (440) Hz` | the nearest note as text, such as `A4` or `C#5` |
| `heard note (Middle C)` | true if that note is playing right now |

## Add it to a project

1. Put these files in the top level of a public GitHub repository.
2. In MakeCode, open your project and choose **Extensions**.
3. Paste the address of your repository and select the result.

## Example

```typescript
basic.forever(function () {
    const hz = soundNote.frequency()
    if (hz > 0) {
        basic.showString(soundNote.noteName(hz))
    } else {
        basic.clearScreen()
    }
})
```

## Good to know

- It hears one note at a time, from about 75 Hz to 2100 Hz. Chords do not work.
- `sound frequency` and `heard note` each listen for about a tenth of a second. To check for
  several notes, store `sound frequency` in a variable once and compare that.
- The simulator always reports 440 Hz. Test on a real micro:bit V2.
- To change how loud a sound must be, edit `SOUND_NOTE_MIN_LEVEL` in `sound-note.cpp`.

## License

MIT

#### Metadata (used for search, rendering)

* for PXT/microbit
