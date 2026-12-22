#include "pxt.h"

#if MICROBIT_CODAL
#include "MicroBit.h"
#include "DataStream.h"
#include "StreamSplitter.h"
#include "pitch.h"

// Quietest sound to analyse. Raise it if background noise triggers notes,
// lower it if quiet notes are missed.
#define SOUND_NOTE_MIN_LEVEL 10.0f

// Receives raw microphone samples and keeps the next PITCH_SAMPLES of them.
class NoteListener : public codal::DataSink {
    codal::SplitterChannel *source;

  public:
    int16_t samples[PITCH_SAMPLES];
    volatile int count;
    volatile bool recording;

    NoteListener(codal::SplitterChannel *source) : source(source), count(0), recording(false) {}

    // Called by the micro:bit each time a block of samples is ready
    virtual int pullRequest() override {
        if (!recording)
            return DEVICE_OK;
        codal::ManagedBuffer block = source->pull();
        int16_t *in = (int16_t *)block.getBytes();
        int length = block.length() / 2;
        int n = count;
        for (int i = 0; i < length && n < PITCH_SAMPLES; i++)
            samples[n++] = in[i];
        count = n;
        if (n >= PITCH_SAMPLES)
            recording = false;
        return DEVICE_OK;
    }
};

static NoteListener *listener = NULL;
#endif

namespace soundNote {

// Listens for about a tenth of a second.
// Returns hundredths of a hertz, or 0 if there is no clear note.
//%
int listen() {
#if MICROBIT_CODAL
    if (listener == NULL) {
        codal::SplitterChannel *channel = uBit.audio.rawSplitter->createChannel();
        if (channel == NULL)
            return 0;
        listener = new NoteListener(channel);
        channel->connect(*listener);
        channel->dataWanted(DATASTREAM_WANTED);
        fiber_sleep(300); // let the microphone settle after switching on
    }

    // Another part of the program may already be listening: wait for it
    static bool busy = false;
    while (busy)
        fiber_sleep(5);
    busy = true;

    listener->count = 0;
    listener->recording = true;
    for (int waited = 0; listener->recording && waited < 1000; waited += 5)
        fiber_sleep(5);

    float hz = 0;
    if (!listener->recording)
        // Ask for the real sample rate: requesting 11000 Hz actually gives 11111 Hz
        hz = detectPitch(listener->samples, uBit.audio.mic->getSampleRate(), SOUND_NOTE_MIN_LEVEL);
    listener->recording = false;

    busy = false;
    return (int)(hz * 100 + 0.5f);
#else
    target_panic(PANIC_VARIANT_NOT_SUPPORTED);
    return 0;
#endif
}

}
