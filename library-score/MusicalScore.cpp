#include "MusicalScore.h"

MusicalScore::MusicalScore() : mTempo(100) {}

MusicalScore::MusicalScore(const TimeSignature& time_signature, const double tempo) : mTimeSignature(time_signature), mTempo(tempo) {}

Waveforms& MusicalScore::getWaveforms(){
    return mWaveforms;
}

const Waveforms& MusicalScore::getWaveforms() const {
    return mWaveforms;
}

Envelopes& MusicalScore::getEnvelopes() {
    return mEnvelopes;
}

const Envelopes& MusicalScore::getEnvelopes() const {
    return mEnvelopes;
}

Instrumentarium& MusicalScore::getInstrumentarium() {
    return mInstruments;
}

const Instrumentarium& MusicalScore::getInstrumentarium() const {
    return mInstruments;
}

TimeSignature& MusicalScore::getTimeSignature() {
    return mTimeSignature;
}

const TimeSignature& MusicalScore::getTimeSignature() const {
    return mTimeSignature;
}

double MusicalScore::getTempo() const {
    return mTempo;
}

void MusicalScore::setTempo(const double tempo) {
    if(tempo > 0) mTempo = tempo;
}

void MusicalScore::addStaff(const MusicalStaff& staff) {
    mStaves.addStaff(staff.getName(), staff);
}

MusicalStaff& MusicalScore::getStaff(const std::string& name) {
    return mStaves.getStaff(name);
}

const MusicalStaff& MusicalScore::getStaff(const std::string& name) const {
    return mStaves.getStaff(name);
}

MusicalStaves& MusicalScore::getStaves() {
    return mStaves;
}

const MusicalStaves& MusicalScore::getStaves() const {
    return mStaves;
}

void MusicalScore::renderStaff(const MusicalStaff& staff, const int samples_per_second, AudioTrack& track) const {
    TimeSignature time;
    // double tempo = 0.0; ----------> THIS LINE WAS THE PROBLEM
    // std::cout << "before staff.render" << std::endl;
    staff.render(time, mTempo, samples_per_second, track);
    // std::cout << "after staff.render" << std::endl;

}

void MusicalScore::renderStaves(const int samples_per_second, std::map<std::string, AudioTrack>& tracks) const {
    MusicalStaves::const_iterator it;
    for (it = mStaves.begin(); it != mStaves.end(); it++) {
        const std::string& staffName = it->first;
        const MusicalStaff& staff = it->second;

        AudioTrack track;
        // std::cout << "Before renderStaff: track.getSamplesPerSecond() = " << track.getSamplesPerSecond() << std::endl;
        renderStaff(staff, samples_per_second, track);
        // std::cout << "Inside renderStaff: track.getSamplesPerSecond() = " << track.getSamplesPerSecond() << std::endl;

        tracks[staffName] = track;
    }
}

void MusicalScore::renderWavChannels(const int samples_per_second, std::vector<AudioTrack>& channels) const {
    std::map<std::string, AudioTrack> tracks;
    renderStaves(samples_per_second, tracks);
    for (const auto& pair : tracks) {
        channels.push_back(pair.second);
    }
}