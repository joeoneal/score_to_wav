#ifndef _MENUDATA_H_
#define _MENUDATA_H_

#include <map>
#include <string>
#include <iostream>

class ActionFunctionData;

class MenuData {
    private:
        // data members
        std::map<std::string, ActionFunctionData> mCommands;

    protected:
        bool actionExistsAux(const std::string& name) const;
        const std::string actionPrefix(const std::string& name) const;

    public:
        MenuData();
        void addAction(const ActionFunctionData& function);
        bool actionExists(const std::string& name) const;
        const ActionFunctionData& getAction(const std::string& name);
        void printActionHelp(std::ostream& out) const;
};



#endif /*_MENUDATA_H_*/
