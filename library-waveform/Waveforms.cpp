#include "Waveforms.h"

Waveforms::Waveforms() {}

void Waveforms::addWaveform(const std::string& name, std::shared_ptr<Waveform> waveform){
    mNamesToWaveforms[name] = waveform;
}

std::shared_ptr<Waveform> Waveforms::getWaveform(const std::string& name) {
    auto iter = mNamesToWaveforms.find(name);
    if (iter != mNamesToWaveforms.end()) {
        return iter->second;
    } else {
        return nullptr;
    }
}

Waveforms::iterator Waveforms::begin() {
    return mNamesToWaveforms.begin();
}

Waveforms::const_iterator Waveforms::begin() const{ 
    return mNamesToWaveforms.begin();
}

Waveforms::iterator Waveforms::end() {
    return mNamesToWaveforms.end();
}
Waveforms::const_iterator Waveforms::end() const {
    return mNamesToWaveforms.end();
}