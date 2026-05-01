#include "ActionFunctionData.h"

ActionFunctionData::ActionFunctionData()
    : mCommandName(""), mCommandFunction(0), mCommandDescription(""), mPrefixLength(0) {}

ActionFunctionData::ActionFunctionData(const std::string& name, const ActionFunctionType& function, const std::string& description) 
    : mCommandName(name), mCommandFunction(function), mCommandDescription(description), mPrefixLength(0) {}
ActionFunctionData::ActionFunctionData(const std::string& name, const ActionFunctionType& function, const std::string& description, const int prefix_length)
    : mCommandName(name), mCommandFunction(function), mCommandDescription(description), mPrefixLength(prefix_length) {}

const std::string& ActionFunctionData::getName() const {
    return mCommandName;
}

ActionFunctionData::ActionFunctionType ActionFunctionData::getFunction() const {
    return mCommandFunction;
}

const std::string& ActionFunctionData::getDescription() const {
    return mCommandDescription;
}

int ActionFunctionData::getPrefixLength() const {
    return mPrefixLength;
}

void ActionFunctionData::setName(const std::string& name) {
    mCommandName = name;
}

void ActionFunctionData::setFunction(ActionFunctionType function) {
    mCommandFunction = function;
}

void ActionFunctionData::setDescription(const std::string& description) {
    mCommandDescription = description;
}

void ActionFunctionData::setPrefixLength(const int length) {
    mPrefixLength = length;
}