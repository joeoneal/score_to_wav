#include "Envelope.h"

Envelope::Envelope(const std::string& name, const std::string& type_name) : name(name), typeName(type_name), maxAmplitude(1.0) {}


Envelope::Envelope(const std::string& name, const std::string& type_name, const double amplitude) : name(name), typeName(type_name), maxAmplitude(amplitude) {}

Envelope::~Envelope() {}

const std::string& Envelope::getName() const {
    return this->name;
}

const std::string& Envelope::getTypeName() const {
    return this->typeName;
}

double Envelope::getMaximumAmplitude() const{
    return this->maxAmplitude;
}

void Envelope::setName(const std::string& name){
    this->name = name;
}

void Envelope::setTypeName(const std::string& type_name){
    this->typeName = type_name;
}

void Envelope::setMaximumAmplitude(const double amplitude){
    if (amplitude > 0) {
        this->maxAmplitude = amplitude;
    }
}