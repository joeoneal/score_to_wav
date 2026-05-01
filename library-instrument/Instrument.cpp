#include "Instrument.h"

Instrument::Instrument() {}
Instrument::Instrument(const std::string& name, std::shared_ptr<Waveform> waveform, std::shared_ptr<Envelope> envelope) 
    : instrument_name(name), iWaveform(waveform), iEnvelope(envelope) {}

const std::string& Instrument::getName() const{
    return instrument_name;
}

std::shared_ptr<Waveform> Instrument::getWaveform() const {
    return iWaveform;
}

std::shared_ptr<Envelope> Instrument::getEnvelope() const {
    return iEnvelope;
}

void Instrument::setName(const std::string& name){
    this->instrument_name = name;
}

void Instrument::setWaveform(std::shared_ptr<Waveform> waveform) {
    this->iWaveform = waveform;
}

void Instrument::setEnvelope(std::shared_ptr<Envelope> envelope){
    this->iEnvelope = envelope;
}

void Instrument::generateSamples(const double frequency, const double seconds, const int samples_per_second, AudioTrack& track) const {

    AudioTrack envelopeTrack;
    envelopeTrack.setSize(samples_per_second, seconds);
    iEnvelope->generateAmplitudes(seconds, samples_per_second, envelopeTrack);

    AudioTrack waveformTrack;
    waveformTrack.setSize(samples_per_second, seconds);
    iWaveform->generateSamples(frequency, seconds, samples_per_second, waveformTrack);

    track = waveformTrack * envelopeTrack;
}