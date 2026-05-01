#include "envelope_test_aux.h"
#include "ADEnvelope.h"
#include "ADSREnvelope.h"
#include "ADREnvelope.h"
#include "wav_file_creator_aux.h"
#include "audio_track_creator_aux.h"
#include <string>
#include <memory>

void fill_audio_track_with_envelope(ApplicationData& app_data) {
    std::string envelopeStyle = app_data.getString("Envelope style: ");
    double maxAmplitude = app_data.getDouble("Maximum amplitude: ");

    std::shared_ptr<Envelope> envelope;

    if (envelopeStyle == "ADSR") {
        double attackSeconds = app_data.getDouble("Attack seconds: ");
        double decaySeconds = app_data.getDouble("Decay seconds: ");
        double releaseSeconds = app_data.getDouble("Release seconds: ");
        double sustainAmplitude = app_data.getDouble("Sustain amplitude: ");
        envelope = std::make_shared<ADSREnvelope>("adsr", maxAmplitude, attackSeconds, decaySeconds, sustainAmplitude, releaseSeconds);
    
    } else if (envelopeStyle == "AD") {
        double attackSeconds = app_data.getDouble("Attack seconds: ");
        envelope = std::make_shared<ADEnvelope>("ad", maxAmplitude, attackSeconds);
    
    } else if (envelopeStyle == "ADR") {
        double attackSeconds = app_data.getDouble("Attack seconds: ");
        double releaseSeconds = app_data.getDouble("Release seconds: ");
        double sustainAmplitude = app_data.getDouble("Sustain amplitude: ");
        envelope = std::make_shared<ADREnvelope>("adsr", maxAmplitude, attackSeconds, sustainAmplitude, releaseSeconds);

    } else {
        app_data.getOutputStream() << "Envelope style '" << envelopeStyle << "' is not known.\n";
        return;
    }

    envelope->setMaximumAmplitude(maxAmplitude);

    AudioTrack& track = app_data.getAudioTrack();
    double totalTime = track.getSeconds();
    int samplesPerSecond = track.getSamplesPerSecond();

    envelope->generateAmplitudes(totalTime, samplesPerSecond, track);

}

int envelope_test(ApplicationData& app_data) {
    configure_audio_track(app_data);
    fill_audio_track_with_envelope(app_data);
    display_audio_track(app_data);
    return 0;
}