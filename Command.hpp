#include <iostream>

#ifndef COMMAND_HPP
#define COMMAND_HPP
#include "SpelModel.hpp"
namespace my_name{
class Command
{
public:
    virtual void execute(SpelModel * model) = 0;
    virtual void undo()  = 0;     
    virtual void redo() = 0;

    virtual ~Command() = default;
};
}
#endif