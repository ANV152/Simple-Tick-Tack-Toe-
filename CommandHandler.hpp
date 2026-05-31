#include "Command.hpp"
#include "SpelModel.hpp"
#include <vector>
#include <iostream>
#ifndef COMMAND_HANDLER_HPP
#define COMMAND_HANDLER_HPP

namespace my_name{
    class CommandHandler{
        private:
            std::vector<Command*> cmdList;
            SpelModel* model;
            unsigned int index ;
            bool isCurrentCmdUndone = false;
            
        public:
            CommandHandler(SpelModel *model):model(model), index(0){}
            ~CommandHandler(){
                for (unsigned int i = index-1; i < cmdList.size(); ++i) {
                    delete cmdList[i];
                    cmdList[i] = nullptr;
                }
            }
            Command *getCommand(){
                // std::cout<< "In getCommand() cmdList length: "<< cmdList.size() << " index: "<< index << std::endl ;
                
                if(index < 1){
                    index = 0 ;
                    return cmdList[0];
                }
                // std::cout<< "Cmd x" << cmdList[index-1]
                else if(isCurrentCmdUndone ){
                    Command *curComand = cmdList[index - 1];
                    index--;
                    isCurrentCmdUndone = false;
                    return curComand;
                }

                return cmdList[index-1];
            }
            void addComand(Command *cmd){
                // std::cout << "Adding command \n";
                if(index < cmdList.size()){
                    for (unsigned int i = index-1; i < cmdList.size(); ++i) {
                        delete cmdList[i];
                        cmdList[i] = nullptr;
                    }
                    // Erase the range [index, cmdList.size())
                    cmdList.erase(cmdList.begin() + index, cmdList.end());
                }
                cmdList.push_back(cmd);
                ++index;
            }
            void undoCommand(){
                if (cmdList.size() == 0)
                {
                    index = 0;
                }
                if(index > 0){
                    cmdList[index-1]->undo();
                    isCurrentCmdUndone = true;
                }
            }
            void redoCommand(){
                if(cmdList.size() == 0)
                    return;
                
                if (index < cmdList.size()) {
                    cmdList[index]->redo(); // Redo the current command pointed by index
                    index++;

                }
                
            }
           
    };
}

#endif