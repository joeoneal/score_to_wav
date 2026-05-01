#include "instrument_test_aux.h"

std::shared_ptr<Waveform> choose_waveform(ApplicationData& app_data) {
    std::string usrChoice = app_data.getString("Waveform style: ");
    if (usrChoice == "sine") {
        std::shared_ptr<SineWaveform>waveform = std::make_shared<SineWaveform>("");
        return waveform;
        // std::cout << "debugger. Created waveform with name: " << waveform->getName() << std::endl;
    } else if (usrChoice == "square") {
        std::shared_ptr<SquareWaveform>waveform = std::make_shared<SquareWaveform>("");
        return waveform;
    } else {
        app_data.getOutputStream() << "Waveform style '" << usrChoice << "' is not known.\n";
        return nullptr;
    }


}
std::shared_ptr<Envelope> choose_envelope(ApplicationData& app_data) {
    std::string usrChoice = app_data.getString("Envelope style: ");
    double maximum_amplitude = app_data.getDouble("Maximum amplitude: ");

    if (usrChoice == "ADSR") {
        std::shared_ptr<ADSREnvelope> envelope = std::make_shared<ADSREnvelope>("");
        envelope->setAttackSeconds(app_data.getDouble("Attack seconds: "));
        envelope->setDecaySeconds(app_data.getDouble("Decay seconds: "));
        envelope->setReleaseSeconds(app_data.getDouble("Release seconds: "));
        envelope->setSustainAmplitude(app_data.getDouble("Sustain amplitude: "));
        envelope->setMaximumAmplitude(maximum_amplitude);
        return envelope;

    } else if (usrChoice == "AD") {
        std::shared_ptr<ADEnvelope> envelope = std::make_shared<ADEnvelope>("");
        envelope->setAttackSeconds(app_data.getDouble("Attack seconds: "));
        envelope->setMaximumAmplitude(maximum_amplitude);
        return envelope;
    } else {
        std::shared_ptr<Envelope> envelope = nullptr;
        app_data.getOutputStream() << "Envelope style '" << usrChoice << "' is not known.\n";
        return envelope;
    }
}

std::shared_ptr<Instrument> create_instrument(ApplicationData& app_data){
    std::shared_ptr<Waveform> waveform = choose_waveform(app_data);
    std::shared_ptr<Envelope> envelope = choose_envelope(app_data);
    return std::make_shared<Instrument>("", waveform, envelope); 
}

void fill_audio_track_from_instrument(ApplicationData& app_data, std::shared_ptr<Instrument> instrument_ptr){
    double frequency = app_data.getDoubleRegister(0);
    AudioTrack& track = app_data.getAudioTrack();
    double seconds = track.getSeconds();
    int samples_per_second = track.getSamplesPerSecond();

    instrument_ptr->generateSamples(frequency, seconds, samples_per_second, track);
}

int instrument_test(ApplicationData& app_data) {
    configure_audio_track_and_wav_file(app_data);
    std::shared_ptr<Instrument> instrument = create_instrument(app_data);
    double frequency = app_data.getDouble("Frequency: ");
    app_data.setDoubleRegister(0, frequency);
    fill_audio_track_from_instrument(app_data, instrument);
    app_data.getChannels().resize(2);

    app_data.getChannels()[0] = app_data.getAudioTrack();
    app_data.getChannels()[1] = app_data.getAudioTrack();

    save_wav_file(app_data);

    return 0;

}