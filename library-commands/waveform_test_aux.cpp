#include "waveform_test_aux.h"
#include "SineWaveform.h"
#include "SquareWaveform.h"
#include "wav_file_creator_aux.h"
#include <string>
#include <memory>


void fill_audio_track_with_waveform(ApplicationData& app_data) {
    std::string waveformStyle = app_data.getString("Waveform style: ");
    double amplitude = app_data.getDouble("Amplitude: ");
    double frequency = app_data.getDouble("Frequency: ");

    std::shared_ptr<Waveform> waveform;
    
    if (waveformStyle == "sine") {
        waveform = std::make_shared<SineWaveform>("sinewave");
    } else if (waveformStyle == "square") {
        waveform = std::make_shared<SquareWaveform>("squarewave");
    } else {
        app_data.getOutputStream() << "Waveform style '" << waveformStyle << "' is not known.\n";
        return;
    }

    waveform->setAmplitude(amplitude);
    AudioTrack& track = app_data.getAudioTrack();
    waveform->generateSamples(frequency, track.getSeconds(), track.getSamplesPerSecond(), track);
}

void fill_channels_with_waveforms(ApplicationData& app_data){
    app_data.getChannels().resize(2);
    for (int i = 0; i < 2; i++) {
        if (i == 0) {
            app_data.getOutputStream() << "Left Channel\n";
            fill_audio_track_with_waveform(app_data);
        } else {
            app_data.getOutputStream() << "Right Channel\n";
            fill_audio_track_with_waveform(app_data);
        }
        app_data.getChannels()[i] = app_data.getAudioTrack();
    }
}

int waveform_test(ApplicationData& app_data){
    configure_audio_track_and_wav_file(app_data);
    fill_channels_with_waveforms(app_data);
    save_wav_file(app_data);
    return 0;
}

// void configure_audio_track(ApplicationData& app_data){
//     int samplesPerSecond = app_data.getInteger("Samples/Second: ");
//     double seconds = app_data.getDouble("Seconds: ");

//     app_data.getAudioTrack().setSamplesPerSecond(samplesPerSecond);
//     app_data.getAudioTrack().setSeconds(seconds);

// }

