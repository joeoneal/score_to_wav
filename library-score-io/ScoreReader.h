#ifndef _SCOREREADER_H_
#define _SCOREREADER_H_

#include "MusicalScore.h"
#include "Waveform.h"
#include "WaveformFactory.h"
#include "Envelope.h"
#include "EnvelopeFactory.h"
#include "ADSREnvelope.h"
#include "ADEnvelope.h"
#include "MusicalStaff.h"
#include "MusicalStaves.h"

#include <iostream>


class ScoreReader {
    public:
        ScoreReader();
        virtual ~ScoreReader();
        void readScore(std::istream& input_stream, MusicalScore& score) const; 
        std::shared_ptr<Waveform>  readWaveform(std::istream& input_stream, MusicalScore& score) const;
        std::shared_ptr<Envelope> readEnvelope(std::istream& is, MusicalScore& score) const;
        std::shared_ptr<Instrument> readInstrument(std::istream& is, MusicalScore& score) const;
        void readStaff(std::istream& is, MusicalScore& score, MusicalStaff& staff) const;

};



#endif /*_SCOREREADER_H_*/