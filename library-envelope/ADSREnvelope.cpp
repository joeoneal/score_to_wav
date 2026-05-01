#include "Envelope.h"
#include "ADSREnvelope.h"


ADSREnvelope::ADSREnvelope(const std::string& name, const std::string& type_name) 
    : Envelope(name, type_name),  attackDuration(0.0), decay(0.0), sustainAmplitude(0.5), releaseDuration(0.0) {}

ADSREnvelope::ADSREnvelope(const std::string& name, const std::string& type_name, const double maximum_amplitude, const double attack_seconds, const double decay_seconds, const double sustain_amplitude, const double release_seconds) 
    : Envelope(name, type_name, maximum_amplitude), attackDuration(attack_seconds), decay(decay_seconds), sustainAmplitude(sustain_amplitude), releaseDuration(release_seconds) {}

ADSREnvelope::ADSREnvelope(const std::string& name) 
    : Envelope(name, "ADSR"),  attackDuration(0.0), decay(0.0), sustainAmplitude(0.5), releaseDuration(0.0) {}

ADSREnvelope::ADSREnvelope(const std::string& name, const double maximum_amplitude, const double attack_seconds, const double decay_seconds, const double sustain_amplitude, const double release_seconds) 
    : Envelope(name, "ADSR", maximum_amplitude), attackDuration(attack_seconds), decay(decay_seconds), sustainAmplitude(sustain_amplitude), releaseDuration(release_seconds) {}

ADSREnvelope::~ADSREnvelope() {}

double ADSREnvelope::getAttackSeconds() const{
    return this->attackDuration;
}

double ADSREnvelope::getDecaySeconds() const {
    return this->decay;
}

double ADSREnvelope::getSustainAmplitude() const {
    return this->sustainAmplitude;
}

double ADSREnvelope::getReleaseSeconds() const{
    return this->releaseDuration;
}

void ADSREnvelope::setAttackSeconds(const double attack_seconds){
    if (attack_seconds > 0) {
        this->attackDuration = attack_seconds;
    }
}

void ADSREnvelope::setDecaySeconds(const double decay_seconds){
    if (decay_seconds > 0) {
        this->decay = decay_seconds;
    }
}

void ADSREnvelope::setSustainAmplitude(const double sustain_amplitude) {
    if (sustain_amplitude > 0) {
        this->sustainAmplitude = sustain_amplitude;
    }
}

void ADSREnvelope::setReleaseSeconds(const double release_seconds){
    if (release_seconds > 0) {
        this->releaseDuration = release_seconds;
    }
}

void ADSREnvelope::generateAmplitudes(const double seconds, const int samples_per_second, AudioTrack& track) const {
    double sum = this->attackDuration + this->decay + this->releaseDuration;
    if (seconds >= sum) {
        track.setSize(samples_per_second, seconds);

        double attack_end = samples_per_second * this->attackDuration;
        double decay_end = samples_per_second * (this->decay + this->attackDuration);
        double sustain_end = samples_per_second * (seconds - this->releaseDuration);
        double release_end = seconds * samples_per_second;


        assignAttackAmplitudes(0.0, attack_end, track, 0.0, this->maxAmplitude);
        assignDecayAmplitudes(attack_end, decay_end, track, this->maxAmplitude, this->sustainAmplitude);
        assignSustainAmplitudes(decay_end, sustain_end, track, this->sustainAmplitude);
        assignReleaseAmplitudes(sustain_end, release_end, track, this->sustainAmplitude, 0.0);
    }
}

void ADSREnvelope::assignAttackAmplitudes(const int begin, const int end, AudioTrack& track, const double a0, const double a1) const {
    for (int i = begin; i < end; i++){
        double value = (i - begin) * (a1 - a0) / (end - begin) + a0;
        track.setValue(i, value);
    }
}

void ADSREnvelope::assignDecayAmplitudes(const int begin, const int end, AudioTrack& track, const double a0, const double a1) const{
    for (int i = begin; i < end; i++){
        double value = (i - begin) * (a1 - a0) / (end - begin) + a0;
        track.setValue(i, value);
    }
}

void ADSREnvelope::assignSustainAmplitudes(const int begin, const int end, AudioTrack& track, const double a0) const {
    for (int i = begin; i < end; i++) {
        track.setValue(i, a0);
    }
}

void ADSREnvelope::assignReleaseAmplitudes(const int begin, const int end, AudioTrack& track, const double a0, const double a1) const {
    for (int i = begin; i < end; i++) {
        double value = (i - begin) * (a1 - a0) / (end - begin) + a0;
        track.setValue(i, value);
    }
}
