#ifndef _MUSICALSTAVES_H_
#define _MUSICALSTAVES_H_

#include "MusicalStaff.h"
#include <string>
#include <map>

class MusicalStaves {
    protected:
        std::map<std::string, MusicalStaff> mStaves;

    public:
        MusicalStaves();
        virtual ~MusicalStaves();
        void addStaff(const std::string& name, const MusicalStaff& staff);
        MusicalStaff& getStaff(const std::string& name);
        const MusicalStaff& getStaff(const std::string& name) const;
        unsigned int size() const;
        typedef std::map<std::string, MusicalStaff>::iterator iterator;
        typedef std::map<std::string, MusicalStaff>::const_iterator const_iterator;
        iterator begin();
        const_iterator begin() const;
        iterator end();
        const_iterator end() const;
};

#endif /*_MUSICALSTAVES_H_*/