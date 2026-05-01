#ifndef _ENVELOPEFACTORY_H_
#define _ENVELOPEFACTORY_H_

#include <vector>
#include <string>
#include <memory>

#include "Envelope.h"
#include "ADSREnvelope.h"
#include "ADREnvelope.h"
#include "ADEnvelope.h"

class EnvelopeFactory {
    public:
        // data members
        const static std::vector<std::string> EnvelopeName;

        // enums
        enum EnvelopeId {
            EN_AD,
            EN_ADR,
            EN_ADSR,
            EN_ERROR
        };

        // methods
        static std::unique_ptr<Envelope> create(EnvelopeId id, const std::string& name);
        static std::unique_ptr<Envelope> create(const std::string& id, const std::string& name);
        static EnvelopeId stringToEnvelopeId(const std::string& id);
        static bool validStringId(const std::string& id);
        virtual ~EnvelopeFactory() = default;


};


#endif /*_ENVELOPEFACTORY_H_*/