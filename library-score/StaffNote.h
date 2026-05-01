#ifndef _STAFFNOTE_H_
#define _STAFFNOTE_H_

#include "Note.h"

class StaffNote {
    protected:
        Note mNote;
        double mStart;

    public:
        StaffNote();
        StaffNote(const Note& note, const double start);
        Note& getNote();
        const Note& getNote() const;
        double getStart() const;
        void setStart(const double start);

};

std::ostream& operator<<(std::ostream& os, const StaffNote& staff_note);



#endif /*_STAFFNOTE_H_*/