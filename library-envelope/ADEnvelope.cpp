#include "ADEnvelope.h"
#include <string>
#include <memory>

ADEnvelope::ADEnvelope(const std::string& name) 
    : ADSREnvelope(name, "AD", 1.0, 0.0, 0.0, 0.0, 0.0) {}

ADEnvelope::ADEnvelope(const std::string& name, const double maximum_amplitude, const double attack_seconds) 
    : ADSREnvelope(name, "AD", maximum_amplitude, attack_seconds, 0.0, 0.0, 0.0) {}

void ADEnvelope::generateAmplitudes(const double seconds, const int samples_per_second, AudioTrack& track) const {
    double attackDur = getAttackSeconds();
    
    if (seconds >= attackDur) {
        track.setSize(samples_per_second, seconds);
        double attack_end = samples_per_second * attackDur;
        double decay_end = seconds * samples_per_second;

        assignAttackAmplitudes(0.0, attack_end, track, 0, this->maxAmplitude);
        assignDecayAmplitudes(attack_end, decay_end, track, this->maxAmplitude, 0);
    }
}