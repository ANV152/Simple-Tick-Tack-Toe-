#############################################################################
#
# Project Makefile
#
# (c) Wouter van Ooijen (www.voti.nl) 2016
#
# This file is in the public domain.
# 
#############################################################################

# source files in this project (main.cpp is automatically assumed)
SOURCES :=sfml_main.cpp wall.cpp Cell.cpp replayButton.cpp

# header files in this project
HEADERS := Cell.hpp replayButton.hpp resetGameCommand.hpp SFML_View.hpp SpelModel.hpp Command.hpp ZetCommand.hpp CommandHandler.hpp SFML_Controller.hpp  MyView.hpp Zet.hpp  wall.hpp 

# other places to look for files for this project
SEARCH  := 

# set REATIVE to the next higher directory 
# and defer to the Makefile.due there
RELATIVE := $(RELATIVE)../
include $(RELATIVE)Makefile.native
