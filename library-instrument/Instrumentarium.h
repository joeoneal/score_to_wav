#ifndef _INSTRUMENTARIUM_H_
#define _INSTRUMENTARIUM_H_

#include <map>
#include <memory>
#include "Instrument.h"

class Instrumentarium {
    private:
        std::map<std::string, std::shared_ptr<Instrument> > mNamesToInstruments;
    
    public:
        typedef std::map<std::string, std::shared_ptr<Instrument> >::iterator iterator;
        typedef std::map<std::string, std::shared_ptr<Instrument> >::const_iterator const_iterator;

        // methods

        Instrumentarium(); 
        virtual ~Instrumentarium() {};
        void addInstrument(const std::string& name, std::shared_ptr<Instrument> instrument);
        std::shared_ptr<Instrument> getInstrument(const std::string& name);
        iterator begin();
        const_iterator begin() const;
        iterator end(); 
        const_iterator end() const; 


};


#endif /*_INSTRUMENTARIUM_H_*/