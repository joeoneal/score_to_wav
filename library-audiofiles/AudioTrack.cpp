#include "AudioTrack.h"


AudioTrack::AudioTrack() : samplesPerSecond(0), seconds(0.0), values() {}

AudioTrack AudioTrack::operator*(const AudioTrack& rhs) const {
    if (this->samplesPerSecond != rhs.samplesPerSecond || this->seconds != rhs.seconds) {
        return AudioTrack();
    }
    AudioTrack result;
    result.setSize(this->samplesPerSecond, this->seconds);

    unsigned int endIndex = this->getSize();
    for (unsigned int i = 0; i < endIndex; i++) {
        result.setValue(i, this->getValue(i) * rhs.getValue(i));
    }
    return result;
}

int AudioTrack::getSamplesPerSecond() const{
    return samplesPerSecond;
}

double AudioTrack::getSeconds() const {
    return seconds;
}

unsigned int AudioTrack::getSize() const{
    return values.size();
}

void AudioTrack::setSamplesPerSecond(const int samples_per_second){
    if (samples_per_second < 1) {
        return;
    }
    this->samplesPerSecond = samples_per_second;
    resizeValues();
}

void AudioTrack::setSeconds(const double seconds){
    if (seconds <= 0) {
        return;
    }
    this->seconds = seconds;
    resizeValues();
}

void AudioTrack::setSize(const int samples_per_second, const double seconds){
    if (samples_per_second <= 0 || seconds <= 0) {
        return;
    }
    this->samplesPerSecond = samples_per_second;
    this->seconds = seconds;
    resizeValues();
}

bool AudioTrack::indexValid(const unsigned int index) const{
    return index < values.size();
}

double AudioTrack::getValue(const unsigned int index) const {
    if (indexValid(index)){
        return values[index];
    }
    return -std::numeric_limits<double>::infinity();
}

void AudioTrack::setValue(const unsigned int index, const double value) {
    if (indexValid(index)){
        values[index] = value;
    }
}
void AudioTrack::resizeValues(){
    unsigned int newSize = samplesPerSecond * seconds;
    values.assign(newSize, 0.0);
}

void AudioTrack::addAt(const AudioTrack& other_track, double offset_seconds) {
    int start_index = static_cast<int>(offset_seconds * samplesPerSecond);
    
    for(int i = 0; i < other_track.getSize(); i++) {
        int main_pos = start_index + i;
        if (main_pos >= 0. && main_pos < getSize()) {
        values[main_pos] += other_track.getValue(i);
        }
    }
}