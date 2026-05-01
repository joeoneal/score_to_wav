#include "ADREnvelope.h"
#include <string>
#include <memory>

ADREnvelope::ADREnvelope(const std::string& name) 
    : ADSREnvelope(name, "ADR", 1.0, 0.0, 0.0, 0.0, 0.0) {}

ADREnvelope::ADREnvelope(const std::string& name, const double maximum_amplitude, const double attack_seconds, const double sustain_amplitude, const double release_seconds) 
    : ADSREnvelope(name, "ADR", maximum_amplitude, attack_seconds, sustain_amplitude, release_seconds, 0.0) {}

void ADREnvelope::generateAmplitudes(const double seconds, const int samples_per_second, AudioTrack& track) const {
    double attackDuration = getAttackSeconds();
    double releaseDuration = getReleaseSeconds();
    double decayDuration = seconds - attackDuration - releaseDuration;
    
    if (seconds >= attackDuration) {
        track.setSize(samples_per_second, seconds);
        double attack_end = samples_per_second * attackDuration;
        double decay_end = samples_per_second * (decayDuration * attackDuration);
        double release_end = seconds * samples_per_second;
        

        assignAttackAmplitudes(0.0, attack_end, track, 0, this->maxAmplitude);
        assignDecayAmplitudes(attack_end, decay_end, track, this->maxAmplitude, 0);
        assignReleaseAmplitudes(decay_end, release_end, track, getSustainAmplitude(), 0.0);
    }
}