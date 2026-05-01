#include "Instrumentarium.h"

Instrumentarium::Instrumentarium() {}

void Instrumentarium::addInstrument(const std::string& name, std::shared_ptr<Instrument> instrument){
    mNamesToInstruments[name] = instrument;
}

std::shared_ptr<Instrument> Instrumentarium::getInstrument(const std::string& name) {
    auto iter = mNamesToInstruments.find(name);
    if (iter != mNamesToInstruments.end()) {
        return iter->second;
    } else {
        return nullptr;
    }
}

Instrumentarium::iterator Instrumentarium::begin() {
    return mNamesToInstruments.begin();
}

Instrumentarium::const_iterator Instrumentarium::begin() const{ 
    return mNamesToInstruments.begin();
}

Instrumentarium::iterator Instrumentarium::end() {
    return mNamesToInstruments.end();
}
Instrumentarium::const_iterator Instrumentarium::end() const {
    return mNamesToInstruments.end();
}