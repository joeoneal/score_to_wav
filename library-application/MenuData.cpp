#include "MenuData.h"
#include "ActionFunctionData.h"

MenuData::MenuData() {}

// protected
bool MenuData::actionExistsAux(const std::string& name) const {
    return mCommands.find(name) != mCommands.end();
 }

const std::string MenuData::actionPrefix(const std::string& name) const {
    if (actionExistsAux(name)) {
        return name;
    }
    for (const auto& entry : mCommands) {
        if (name.substr(0, entry.second.getPrefixLength()) == entry.first) {
            return entry.second.getName();
        }
    }

    return "";
}

// public
void MenuData::addAction(const ActionFunctionData& function) {
    if (mCommands.find(function.getName()) == mCommands.end()) {
        mCommands[function.getName()] = function;
    }
}

bool MenuData::actionExists(const std::string& name) const {
    
    // if (actionExistsAux(name) || actionExistsAux(actionPrefix(name))) {
    //     return true;
    // } else {
    //     return false;
    // }
    
    return actionExistsAux(name) || actionPrefix(name) != "";
}


const ActionFunctionData& MenuData::getAction(const std::string& name) {
    if (actionExists(name)) {
        std::string function = actionPrefix(name);
        return mCommands[function];
    } else {

    static ActionFunctionData defaultAction = ActionFunctionData();
    return defaultAction;
    }
}

void MenuData::printActionHelp(std::ostream& out) const {
    out << "Options are:\n";
    for (const auto& entry : mCommands) {
        out << "  " << entry.first << " - " << entry.second.getDescription() << "\n";
    }
    out << "\n";
}
