#include "EnvelopeFactory.h"

const std::vector<std::string> EnvelopeFactory::EnvelopeName {
    "AD",
    "ADR",
    "ADSR", 
    "error"
};

std::unique_ptr<Envelope> EnvelopeFactory::create(EnvelopeId id, const std::string& name) {
    if (id == EN_AD) { 
        return std::make_unique<ADEnvelope>(name);
    } else if (id == EN_ADR) {
        return std::make_unique<ADREnvelope>(name);
    } else if (id == EN_ADSR) {
        return std::make_unique<ADSREnvelope>(name);
    } else {
        return nullptr;
    }
}
std::unique_ptr<Envelope> EnvelopeFactory::create(const std::string& id, const std::string& name) {
    EnvelopeId envID = stringToEnvelopeId(id);
    if(envID != EN_ERROR) {
        return create(envID, name);
    } else {
        return nullptr;
    }
}
EnvelopeFactory::EnvelopeId EnvelopeFactory::stringToEnvelopeId(const std::string& id) {
    for (size_t i = 0; i < EnvelopeName.size(); i++) {
        if (EnvelopeName[i] == id) {
            return static_cast<EnvelopeId>(i);
        }
    }
    return EN_ERROR;
}
bool EnvelopeFactory::validStringId(const std::string& id) {
    for (size_t i = 0; i < EnvelopeName.size(); i++) {
        if (EnvelopeName[i] == id) {
            return true;
        }
    }
    return false;
}
