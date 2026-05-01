#include "Envelopes.h"

Envelopes::Envelopes() {}

void Envelopes::addEnvelope(const std::string& name, std::shared_ptr<Envelope> envelope) {
    mNamesToEnvelopes[name] = envelope;
}

std::shared_ptr<Envelope> Envelopes::getEnvelope(const std::string& name) {
    auto iter = mNamesToEnvelopes.find(name);
    if (iter != mNamesToEnvelopes.end()) {
        return iter->second;
    } else {
        return nullptr;
    }
}

Envelopes::iterator Envelopes::begin() {
    return mNamesToEnvelopes.begin();
}

Envelopes::const_iterator Envelopes::begin() const {
    return mNamesToEnvelopes.begin();
}

Envelopes::iterator Envelopes::end() {
    return mNamesToEnvelopes.end();
}

Envelopes::const_iterator Envelopes::end() const {
    return mNamesToEnvelopes.end();
}
