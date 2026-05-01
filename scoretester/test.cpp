#include <fstream>
#include "MusicalScore.h"
#include "ScoreReader.h"
#include "MusicalStaff.h"
#include <iostream>
#include "Instrumentarium.h"
#include "Instrument.h"
#include "Waveform.h"   // Assuming you have these headers
#include "Envelope.h"    // Assuming you have these headers

int main() {
    MusicalScore score;
    ScoreReader reader;
    MusicalStaff staff;
    Instrumentarium ins;

    // Creating shared pointers to Waveform and Envelope (assuming default constructors)
    std::shared_ptr<Waveform> waveform = std::make_shared<Waveform>();  
    std::shared_ptr<Envelope> envelope = std::make_shared<Envelope>();  

    // Creating an Instrument with the required constructor
    std::shared_ptr<Instrument> instrument = std::make_shared<Instrument>("instrument-name", waveform, envelope);

    // Preload the instrument that will be used in the test file
    ins.addInstrument("instrument-name", instrument);  // Assuming you add by name
    score.getInstrumentarium().addInstrument("instrument-name", instrument);  // Add to score's instrumentarium

    std::ifstream input_file("testscore.score");
    if (!input_file) {
        std::cerr << "Couldn't open testscore.score\n";
        return 1;
    }

    // Reading the staff data
    reader.readStaff(input_file, score, staff);

    // Print out the results for verification
    std::cout << "Staff name: " << staff.getName() << "\n";

    if (staff.getInstrument()) {
        std::cout << "Instrument: " << staff.getInstrument()->getName() << "\n";
    } else {
        std::cout << "Instrument: nullptr\n";
    }

    std::cout << "Note count: " << staff.getNotes().size() << "\n";

    return 0;
}
