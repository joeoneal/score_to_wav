#include "MusicalStaves.h"

MusicalStaves::MusicalStaves() {}

MusicalStaves::~MusicalStaves() {}

void MusicalStaves::addStaff(const std::string& name, const MusicalStaff& staff){
    mStaves.insert({name, staff});
}

MusicalStaff& MusicalStaves::getStaff(const std::string& name) {
    bool exists = mStaves.find(name) != mStaves.end();
    if (exists) {
        return mStaves[name];
    } else {
        static MusicalStaff staff("null", nullptr);
        return staff;
    }
}

const MusicalStaff& MusicalStaves::getStaff(const std::string& name) const {
    auto it = mStaves.find(name);
    if (it != mStaves.end()) {
        return it->second;
    } else {
        static MusicalStaff staff("null", nullptr);
        return staff;
    }
}

unsigned int MusicalStaves::size() const {
    return mStaves.size();
}

MusicalStaves::iterator MusicalStaves::begin() {
    return mStaves.begin();
}

MusicalStaves::const_iterator MusicalStaves::begin() const {
    return mStaves.begin();
}

MusicalStaves::iterator MusicalStaves::end() {
    return mStaves.end();
}

MusicalStaves::const_iterator MusicalStaves::end() const {
    return mStaves.end();
}