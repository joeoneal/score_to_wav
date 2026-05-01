#include "WaveformFactory.h"

const std::vector<std::string> WaveformFactory::WaveformName {
    "sine",
    "square",
    "error"
};

std::unique_ptr<Waveform> WaveformFactory::create(WaveformId id, const std::string& name){
    if (id == WF_SINE) { 
        return std::make_unique<SineWaveform>(name);
    } else if (id == WF_SQUARE) {
        return std::make_unique<SquareWaveform>(name);
    } else {
        return nullptr;
    }
}

std::unique_ptr<Waveform> WaveformFactory::create(const std::string& id, const std::string& name){
    WaveformId waveID = stringToWaveformId(id);
    if(waveID != WF_ERROR) {
        return create(waveID, name);
    } else {
        return nullptr;
    }
}

WaveformFactory::WaveformId WaveformFactory::stringToWaveformId(const std::string& id) {
    for (size_t i = 0; i < WaveformName.size(); i++) {
        if (WaveformName[i] == id) {
            return static_cast<WaveformId>(i);
        }
    }
    return WF_ERROR;
}

bool WaveformFactory::validStringId(const std::string& id) {
    for (size_t i = 0; i < WaveformName.size(); i++) {
        if (WaveformName[i] == id) {
            return true;
        }
    }
    return false;
}